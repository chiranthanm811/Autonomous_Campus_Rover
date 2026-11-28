/*
 * Campus Rover v2.0 — Continuous Radar Sweep Diagnostic Sketch
 */

#include <ESP32Servo.h>

#define PIN_TRIG_FRONT   5
#define PIN_ECHO_FRONT   18
#define PIN_TRIG_REAR    4
#define PIN_ECHO_REAR    19

#define PIN_SERVO_FRONT  12
#define PIN_SERVO_REAR   23

#define SWEEP_MIN_ANGLE  45
#define SWEEP_MAX_ANGLE  135
#define SWEEP_STEP       10
#define STEP_DELAY_MS    35

Servo servoFront;
Servo servoRear;

int currentAngle = SWEEP_MIN_ANGLE;
int sweepDirection = 1;

float readUltrasonic(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 20000);
  if (duration == 0) return 300.0;
  return duration * 0.0343 / 2.0;
}

String getRadarBar(float distanceCm) {
  if (distanceCm > 150.0) return "[          ] CLEAR";
  int bars = map((int)distanceCm, 5, 150, 10, 1);
  bars = constrain(bars, 1, 10);
  String visual = "[";
  for (int i = 0; i < 10; i++) {
    visual += (i < bars) ? "#" : " ";
  }
  visual += "] " + String((int)distanceCm) + " cm";
  return visual;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- CAMPUS ROVER v2.0 RADAR SWEEP TEST ---");

  pinMode(PIN_TRIG_FRONT, OUTPUT); pinMode(PIN_ECHO_FRONT, INPUT);
  pinMode(PIN_TRIG_REAR,  OUTPUT); pinMode(PIN_ECHO_REAR,  INPUT);

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  servoFront.setPeriodHertz(50);
  servoRear.setPeriodHertz(50);
  servoFront.attach(PIN_SERVO_FRONT, 500, 2400);
  servoRear.attach(PIN_SERVO_REAR, 500, 2400);

  servoFront.write(SWEEP_MIN_ANGLE);
  servoRear.write(SWEEP_MIN_ANGLE);
  delay(500);
}

void loop() {
  servoFront.write(currentAngle);
  servoRear.write(currentAngle);
  delay(STEP_DELAY_MS);

  float distF = readUltrasonic(PIN_TRIG_FRONT, PIN_ECHO_FRONT);
  delay(12);
  float distR = readUltrasonic(PIN_TRIG_REAR,  PIN_ECHO_REAR);

  Serial.printf("Angle: %3d deg | FRONT: %-18s | REAR: %-18s\n", 
                currentAngle, 
                getRadarBar(distF).c_str(), 
                getRadarBar(distR).c_str());

  currentAngle += (sweepDirection * SWEEP_STEP);

  if (currentAngle >= SWEEP_MAX_ANGLE) {
    currentAngle = SWEEP_MAX_ANGLE;
    sweepDirection = -1;
  } else if (currentAngle <= SWEEP_MIN_ANGLE) {
    currentAngle = SWEEP_MIN_ANGLE;
    sweepDirection = 1;
  }
}
