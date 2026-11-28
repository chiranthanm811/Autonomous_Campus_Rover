/*
 * Campus Rover v2.0 — Phase 4 Bench Smoke-Test Diagnostic Sketch
 */

#include <ESP32Servo.h>

#define PIN_BATT_ADC     32

#define PIN_TRIG_FRONT   5
#define PIN_ECHO_FRONT   18
#define PIN_TRIG_REAR    4
#define PIN_ECHO_REAR    19
#define PIN_TRIG_LEFT    2
#define PIN_ECHO_LEFT    16
#define PIN_TRIG_RIGHT   15
#define PIN_ECHO_RIGHT   17

#define PIN_SERVO_FRONT  12
#define PIN_SERVO_REAR   23

#define PIN_IR_FL        34
#define PIN_IR_FR        35
#define PIN_IR_RL        36
#define PIN_IR_RR        39

#define PIN_BOOT_BTN     0

Servo servoFront;
Servo servoRear;

float readUltrasonic(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 25000);
  if (duration == 0) return 400.0;
  return duration * 0.0343 / 2.0;
}

void runServoTest() {
  Serial.println("\n--- [TEST] SWEEPING SERVOS ---");
  servoFront.write(60);
  servoRear.write(60);
  delay(500);
  servoFront.write(120);
  servoRear.write(120);
  delay(500);
  servoFront.write(90);
  servoRear.write(90);
  delay(300);
  Serial.println("--- [TEST] SERVOS CENTERED (90 DEG) ---\n");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- CAMPUS ROVER v2.0 BENCH DIAGNOSTIC ---");

  pinMode(PIN_TRIG_FRONT, OUTPUT); pinMode(PIN_ECHO_FRONT, INPUT);
  pinMode(PIN_TRIG_REAR,  OUTPUT); pinMode(PIN_ECHO_REAR,  INPUT);
  pinMode(PIN_TRIG_LEFT,  OUTPUT); pinMode(PIN_ECHO_LEFT,  INPUT);
  pinMode(PIN_TRIG_RIGHT, OUTPUT); pinMode(PIN_ECHO_RIGHT, INPUT);

  pinMode(PIN_IR_FL, INPUT);
  pinMode(PIN_IR_FR, INPUT);
  pinMode(PIN_IR_RL, INPUT);
  pinMode(PIN_IR_RR, INPUT);

  pinMode(PIN_BOOT_BTN, INPUT_PULLUP);

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  servoFront.setPeriodHertz(50);
  servoRear.setPeriodHertz(50);
  servoFront.attach(PIN_SERVO_FRONT, 500, 2400);
  servoRear.attach(PIN_SERVO_REAR, 500, 2400);
  servoFront.write(90);
  servoRear.write(90);

  Serial.println("Sensors initialized. Click BOOT button to test servos.\n");
}

void loop() {
  if (digitalRead(PIN_BOOT_BTN) == LOW) {
    Serial.println(">>> BOOT BUTTON PRESSED! <<<");
    runServoTest();
    delay(400);
  }

  int rawADC = analogRead(PIN_BATT_ADC);
  float pinVolts = (rawADC / 4095.0) * 3.3;
  float battV = pinVolts * 11.0;

  if (battV < 4.0) {
    Serial.print("[BATT: USB Power] ");
  } else {
    float battPct = constrain(((battV - 9.6) / (12.6 - 9.6)) * 100.0, 0.0, 100.0);
    Serial.printf("[BATT: %4.1fV (%3.0f%%)] ", battV, battPct);
  }

  float distF = readUltrasonic(PIN_TRIG_FRONT, PIN_ECHO_FRONT); delay(15);
  float distR = readUltrasonic(PIN_TRIG_REAR,  PIN_ECHO_REAR);  delay(15);
  float distL = readUltrasonic(PIN_TRIG_LEFT,  PIN_ECHO_LEFT);  delay(15);
  float distS = readUltrasonic(PIN_TRIG_RIGHT, PIN_ECHO_RIGHT); delay(15);

  Serial.printf("[SONAR F:%3.0f R:%3.0f L:%3.0f R:%3.0f cm] ", distF, distR, distL, distS);

  bool cliffFL = (digitalRead(PIN_IR_FL) == HIGH);
  bool cliffFR = (digitalRead(PIN_IR_FR) == HIGH);
  bool cliffRL = (digitalRead(PIN_IR_RL) == HIGH);
  bool cliffRR = (digitalRead(PIN_IR_RR) == HIGH);

  Serial.print("[CLIFF: ");
  Serial.print(cliffFL ? "FL! " : "fl  ");
  Serial.print(cliffFR ? "FR! " : "fr  ");
  Serial.print(cliffRL ? "RL! " : "rl  ");
  Serial.print(cliffRR ? "RR! " : "rr  ");
  Serial.print("]");

  Serial.println();
  delay(250);
}
