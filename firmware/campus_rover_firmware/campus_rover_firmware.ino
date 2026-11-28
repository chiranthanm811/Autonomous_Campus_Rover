/*
 * Campus Rover v2.0 — Phase 5 Master Reflex & UDP Firmware (with MPU6050 Heading Hold)
 * Platform: ESP32 DevKit V1
 * Network: Wi-Fi UDP (20 Hz Telemetry, ~50-100 Hz Local Reflex & Gyro Loop)
 */

#include <WiFi.h>
#include <WiFiUdp.h>
#include <Wire.h>
#include <ESP32Servo.h>

// ======================== WI-FI CONFIGURATION ========================
// Store WIFI_SSID and WIFI_PASS in secrets.h (copy from secrets.example.h)
#include "secrets.h"
const unsigned int UDP_PORT = 8888;

WiFiUDP udp;
char incomingPacket[255];
char replyPacket[255];

// ======================== MPU6050 CONFIGURATION ========================
#define MPU_ADDR         0x68
#define PIN_I2C_SDA      21
#define PIN_I2C_SCL      22

// Verified: rotating LEFT (CCW) increases Yaw (+90 deg)
const float GYRO_Z_SIGN  = 1.0f;
const float HEADING_KP   = 1.2f;   // PWM trim per degree of drift
const int MAX_TRIM_PWM   = 22;     // Max steering trim so both sides stay powered

bool mpuReady            = false;
bool headingHoldEnabled  = true;
float gyroZ_offset       = 0.0f;
float yawAngle           = 0.0f;
float targetYaw          = 0.0f;
bool headingLocked       = false;
unsigned long lastMpuUs  = 0;

// ======================== PIN ASSIGNMENTS ========================
// Battery ADC Monitor (10k / 1k divider -> 11.0x multiplier)
#define PIN_BATT_ADC     32

// 4x HC-SR04 Ultrasonics (ECHO pins via 1k/2k 5V->3.3V dividers)
#define PIN_TRIG_FRONT   5
#define PIN_ECHO_FRONT   18
#define PIN_TRIG_REAR    4
#define PIN_ECHO_REAR    19
#define PIN_TRIG_LEFT    2
#define PIN_ECHO_LEFT    16
#define PIN_TRIG_RIGHT   15
#define PIN_ECHO_RIGHT   17

// 2x SG90 Micro Servos
#define PIN_SERVO_FRONT  12
#define PIN_SERVO_REAR   23

// 4x Corner IR Cliff Sensors (Input-only pins, active HIGH on drop-off)
#define PIN_IR_FL        34
#define PIN_IR_FR        35
#define PIN_IR_RL        36
#define PIN_IR_RR        39

// Built-in BOOT Button (Manual E-Stop)
#define PIN_BOOT_BTN     0

// 2x BTS7960 Motor Drivers
#define PIN_LEFT_RPWM    26
#define PIN_LEFT_LPWM    27
#define PIN_RIGHT_RPWM   25
#define PIN_RIGHT_LPWM   33

// ======================== MOTOR SPEED & KICK-START ========================
// Adjustable live over UDP ('+' / '-'), full range unlocked up to MAX_PWM (255)
const int MIN_PWM             = 60;
const int MAX_PWM             = 255;
int drivePWM                  = 155;   // ~61% steady drive power for floor weight
int turnPWM                   = 190;   // ~75% power to overcome 4WD skid-steer friction
const int KICK_PWM            = 230;   // 90% startup burst to break tyre static friction
const unsigned long KICK_MS   = 140;
unsigned long moveStartTime   = 0;

const float OBSTACLE_STOP_CM  = 30.0f;

// ======================== TIMING & SAFETY ========================
unsigned long lastCommandTime = 0;
const unsigned long WATCHDOG_TIMEOUT_MS = 500; // Stop if UDP drops for >500ms
bool emergencyStop     = false;
bool cliffGuardEnabled = false; // Disabled for elevated wheel testing; press 'C' in teleop to toggle ON

char activeCmd = 'S';
char prevCmd   = 'S';

unsigned long lastTelemetryTime = 0;
unsigned long lastSerialTime    = 0;
float distFront = 400.0f, distRear = 400.0f, distLeft = 400.0f, distRight = 400.0f;
float batteryVolts = 0.0f, batteryPercent = 0.0f;
bool cliffFL = false, cliffFR = false, cliffRL = false, cliffRR = false;

Servo servoFront;
Servo servoRear;

// ======================== MOTOR PRIMITIVES ========================
void setMotors(int leftFwd, int leftRev, int rightFwd, int rightRev) {
  analogWrite(PIN_LEFT_RPWM,  constrain(leftFwd,  0, MAX_PWM));
  analogWrite(PIN_LEFT_LPWM,  constrain(leftRev,  0, MAX_PWM));
  analogWrite(PIN_RIGHT_RPWM, constrain(rightFwd, 0, MAX_PWM));
  analogWrite(PIN_RIGHT_LPWM, constrain(rightRev, 0, MAX_PWM));
}

void stopMotors() {
  setMotors(0, 0, 0, 0);
}

int applyKickStart(int baseSpeed, unsigned long now) {
  if (now - moveStartTime < KICK_MS) {
    return max(baseSpeed, KICK_PWM);
  }
  return baseSpeed;
}

void driveForwardWithHeading(int baseSpeed, unsigned long now) {
  int speed = applyKickStart(baseSpeed, now);
  int trim = 0;
  if (mpuReady && headingHoldEnabled && headingLocked) {
    float error = targetYaw - yawAngle;
    trim = constrain((int)(error * HEADING_KP), -MAX_TRIM_PWM, MAX_TRIM_PWM);
  }
  int leftPWM  = constrain(speed - trim, 0, MAX_PWM);
  int rightPWM = constrain(speed + trim, 0, MAX_PWM);
  setMotors(leftPWM, 0, rightPWM, 0);
}

void driveBackwardWithHeading(int baseSpeed, unsigned long now) {
  int speed = applyKickStart(baseSpeed, now);
  int trim = 0;
  if (mpuReady && headingHoldEnabled && headingLocked) {
    float error = targetYaw - yawAngle;
    trim = constrain((int)(error * HEADING_KP), -MAX_TRIM_PWM, MAX_TRIM_PWM);
  }
  int leftPWM  = constrain(speed + trim, 0, MAX_PWM);
  int rightPWM = constrain(speed - trim, 0, MAX_PWM);
  setMotors(0, leftPWM, 0, rightPWM);
}

void spinLeft(int baseSpeed, unsigned long now) {
  int speed = applyKickStart(baseSpeed, now);
  setMotors(0, speed, speed, 0);
}

void spinRight(int baseSpeed, unsigned long now) {
  int speed = applyKickStart(baseSpeed, now);
  setMotors(speed, 0, 0, speed);
}

// ======================== MPU6050 HELPERS ========================
void initMPU6050() {
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);

  Wire.beginTransmission(MPU_ADDR);
  if (Wire.endTransmission() != 0) {
    Serial.println("[WARN] MPU6050 not detected at 0x68! Heading hold disabled.");
    mpuReady = false;
    return;
  }

  // Wake up MPU6050 (Register 0x6B = 0)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission(true);

  // Set Gyro full scale +/- 250 deg/s (Register 0x1B = 0 -> 131.0 LSB/(deg/s))
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1B);
  Wire.write(0x00);
  Wire.endTransmission(true);

  Serial.print("Calibrating MPU6050 Gyro Z (Keep rover still)...");
  long sum = 0;
  int validSamples = 0;
  for (int i = 0; i < 300; i++) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x47); // GYRO_ZOUT_H
    Wire.endTransmission(false);
    if (Wire.requestFrom(MPU_ADDR, 2, true) == 2) {
      int16_t rawZ = (int16_t)((Wire.read() << 8) | Wire.read());
      sum += rawZ;
      validSamples++;
    }
    delay(4);
  }

  if (validSamples > 0) {
    gyroZ_offset = (float)sum / (float)validSamples;
    mpuReady = true;
    Serial.printf(" DONE! (Offset: %.2f)\n", gyroZ_offset);
  } else {
    mpuReady = false;
    Serial.println(" FAILED (Read error)");
  }
  lastMpuUs = micros();
}

void updateMPU6050() {
  if (!mpuReady) return;

  unsigned long nowUs = micros();
  float dt = (nowUs - lastMpuUs) / 1000000.0f;
  lastMpuUs = nowUs;

  if (dt <= 0.0f || dt > 0.25f) return;

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x47); // GYRO_ZOUT_H
  Wire.endTransmission(false);
  if (Wire.requestFrom(MPU_ADDR, 2, true) != 2) return;

  int16_t rawZ = (int16_t)((Wire.read() << 8) | Wire.read());
  float gyroZ_rate = ((rawZ - gyroZ_offset) / 131.0f) * GYRO_Z_SIGN;

  if (fabs(gyroZ_rate) > 0.25f) {
    yawAngle += gyroZ_rate * dt;
  }
}

// ======================== ULTRASONIC HELPER ========================
float pingUltrasonic(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 20000); // 20ms timeout (~340 cm)
  if (duration == 0) return 300.0f;
  return duration * 0.0343f / 2.0f;
}

// ======================== BATTERY HELPER ========================
void updateBattery() {
  int raw = analogRead(PIN_BATT_ADC);
  float pinV = (raw / 4095.0f) * 3.3f;
  batteryVolts = pinV * 11.0f; // 10k / 1k voltage divider multiplier

  if (batteryVolts < 4.0f) {
    batteryPercent = 100.0f; // USB test power mode
  } else {
    batteryPercent = constrain(((batteryVolts - 9.6f) / (12.6f - 9.6f)) * 100.0f, 0.0f, 100.0f);
  }
}

// ======================== SETUP ========================
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n==============================================");
  Serial.println("   CAMPUS ROVER v2.0 — PHASE 5 FIRMWARE       ");
  Serial.println("==============================================");

  // Motor Pins (attach early so analogWrite keeps LEDC Timers 0/1)
  pinMode(PIN_LEFT_RPWM,  OUTPUT);
  pinMode(PIN_LEFT_LPWM,  OUTPUT);
  pinMode(PIN_RIGHT_RPWM, OUTPUT);
  pinMode(PIN_RIGHT_LPWM, OUTPUT);
  stopMotors();

  // Ultrasonic Pins
  pinMode(PIN_TRIG_FRONT, OUTPUT); pinMode(PIN_ECHO_FRONT, INPUT);
  pinMode(PIN_TRIG_REAR,  OUTPUT); pinMode(PIN_ECHO_REAR,  INPUT);
  pinMode(PIN_TRIG_LEFT,  OUTPUT); pinMode(PIN_ECHO_LEFT,  INPUT);
  pinMode(PIN_TRIG_RIGHT, OUTPUT); pinMode(PIN_ECHO_RIGHT, INPUT);

  // Cliff Sensors
  pinMode(PIN_IR_FL, INPUT);
  pinMode(PIN_IR_FR, INPUT);
  pinMode(PIN_IR_RL, INPUT);
  pinMode(PIN_IR_RR, INPUT);

  // Onboard BOOT Button
  pinMode(PIN_BOOT_BTN, INPUT_PULLUP);

  // Servos on isolated LEDC Timers 2 and 3
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  servoFront.setPeriodHertz(50);
  servoRear.setPeriodHertz(50);
  servoFront.attach(PIN_SERVO_FRONT, 500, 2400);
  servoRear.attach(PIN_SERVO_REAR, 500, 2400);
  servoFront.write(90);
  servoRear.write(90);

  // Calibrate MPU6050 before starting Wi-Fi
  initMPU6050();

  // Connect to Wi-Fi
  Serial.println("Connecting to Wi-Fi: " + String(WIFI_SSID));
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n>>> WI-FI CONNECTED! <<<");
  Serial.print("ROVER IP ADDRESS: ");
  Serial.println(WiFi.localIP());

  // Start UDP Listener
  udp.begin(UDP_PORT);
  Serial.printf("UDP Server listening on port %d\n\n", UDP_PORT);

  lastCommandTime = millis();
  lastMpuUs = micros();
}

// ======================== MAIN LOOP (~50-100 Hz Reflex) ========================
void loop() {
  unsigned long now = millis();

  // 1. UPDATE MPU6050 HEADING
  updateMPU6050();

  // 2. FAST CLIFF & E-STOP REFLEX (< 5 ms)
  cliffFL = (digitalRead(PIN_IR_FL) == HIGH);
  cliffFR = (digitalRead(PIN_IR_FR) == HIGH);
  cliffRL = (digitalRead(PIN_IR_RL) == HIGH);
  cliffRR = (digitalRead(PIN_IR_RR) == HIGH);

  bool bootPressed    = (digitalRead(PIN_BOOT_BTN) == LOW);
  bool cliffRaw       = (cliffFL || cliffFR || cliffRL || cliffRR);
  bool cliffTriggered = cliffGuardEnabled && cliffRaw;

  if (cliffTriggered || bootPressed) {
    stopMotors();
    emergencyStop = true;
    activeCmd = 'S';
    headingLocked = false;
  } else {
    emergencyStop = false;
  }

  // 3. STAGGERED ULTRASONIC PINGS (One sensor every 15ms)
  static int sonarIdx = 0;
  static unsigned long lastPingTime = 0;
  if (now - lastPingTime >= 15) {
    lastPingTime = now;
    if (sonarIdx == 0)      distFront = pingUltrasonic(PIN_TRIG_FRONT, PIN_ECHO_FRONT);
    else if (sonarIdx == 1) distRear  = pingUltrasonic(PIN_TRIG_REAR,  PIN_ECHO_REAR);
    else if (sonarIdx == 2) distLeft  = pingUltrasonic(PIN_TRIG_LEFT,  PIN_ECHO_LEFT);
    else if (sonarIdx == 3) distRight = pingUltrasonic(PIN_TRIG_RIGHT, PIN_ECHO_RIGHT);
    sonarIdx = (sonarIdx + 1) % 4;
  }

  // 4. READ INCOMING UDP COMMANDS
  while (udp.parsePacket() > 0) {
    int len = udp.read(incomingPacket, sizeof(incomingPacket) - 1);
    if (len > 0) {
      incomingPacket[len] = '\0';
      char cmd = incomingPacket[0];

      if (cmd == 'T') {
        yawAngle = 0.0f;
        targetYaw = 0.0f;
      } else if (cmd == 'H') {
        headingHoldEnabled = !headingHoldEnabled;
        if (headingHoldEnabled) targetYaw = yawAngle;
      } else if (cmd == 'C') {
        cliffGuardEnabled = !cliffGuardEnabled;
      } else if (cmd == '+') {
        drivePWM = constrain(drivePWM + 10, MIN_PWM, MAX_PWM);
        turnPWM  = constrain(drivePWM + 35, MIN_PWM, MAX_PWM);
      } else if (cmd == '-') {
        drivePWM = constrain(drivePWM - 10, MIN_PWM, MAX_PWM);
        turnPWM  = constrain(drivePWM + 35, MIN_PWM, MAX_PWM);
      } else if (cmd == 'F' || cmd == 'B' || cmd == 'L' || cmd == 'R' || cmd == 'S') {
        lastCommandTime = now;
        activeCmd = cmd;
      }
    }
  }

  // 5. WATCHDOG FAILSAFE (Halt if no drive/keepalive signal within 500ms)
  if (now - lastCommandTime > WATCHDOG_TIMEOUT_MS) {
    activeCmd = 'S';
  }

  // 6. APPLY CONTINUOUS MOTOR CONTROL & HEADING HOLD EVERY LOOP
  if (emergencyStop || activeCmd == 'S') {
    stopMotors();
    headingLocked = false;
  } else if (activeCmd == 'F') {
    if (distFront > OBSTACLE_STOP_CM) {
      if (prevCmd != 'F') {
        moveStartTime = now;
        targetYaw = yawAngle;
        headingLocked = true;
      }
      driveForwardWithHeading(drivePWM, now);
    } else {
      stopMotors();
      headingLocked = false;
    }
  } else if (activeCmd == 'B') {
    if (distRear > OBSTACLE_STOP_CM) {
      if (prevCmd != 'B') {
        moveStartTime = now;
        targetYaw = yawAngle;
        headingLocked = true;
      }
      driveBackwardWithHeading(drivePWM, now);
    } else {
      stopMotors();
      headingLocked = false;
    }
  } else if (activeCmd == 'L') {
    if (prevCmd != 'L') moveStartTime = now;
    headingLocked = false;
    spinLeft(turnPWM, now);
  } else if (activeCmd == 'R') {
    if (prevCmd != 'R') moveStartTime = now;
    headingLocked = false;
    spinRight(turnPWM, now);
  }

  prevCmd = activeCmd;

  // 7. STREAM TELEMETRY TO LAPTOP (20 Hz)
  if (now - lastTelemetryTime >= 50) {
    lastTelemetryTime = now;
    updateBattery();

    if (udp.remoteIP()) {
      snprintf(
        replyPacket, sizeof(replyPacket),
        "{\"v\":%.2f,\"pct\":%.0f,\"f\":%.0f,\"b\":%.0f,\"l\":%.0f,\"r\":%.0f,\"yaw\":%.1f,\"hh\":%d,\"pwm\":%d,\"cliff\":%d,\"ce\":%d}",
        batteryVolts, batteryPercent, distFront, distRear, distLeft, distRight,
        yawAngle, headingHoldEnabled ? 1 : 0, drivePWM, emergencyStop ? 1 : 0, cliffGuardEnabled ? 1 : 0
      );

      udp.beginPacket(udp.remoteIP(), udp.remotePort());
      udp.print(replyPacket);
      udp.endPacket();
    }
  }

  // 8. SERIAL HEARTBEAT EVERY 3 SECONDS (so Serial Monitor always shows IP & live state)
  if (now - lastSerialTime >= 3000) {
    lastSerialTime = now;
    Serial.printf("[HEARTBEAT] IP:%s | BATT:%.1fV | YAW:%.1f | PWM:%d | CMD:%c | CLIFF:%s (GUARD:%s)\n",
                  WiFi.localIP().toString().c_str(), batteryVolts, yawAngle, drivePWM, activeCmd,
                  emergencyStop ? "YES" : "NO", cliffGuardEnabled ? "ON" : "OFF");
  }

  delay(5);
}
