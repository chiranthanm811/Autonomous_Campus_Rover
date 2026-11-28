/*
 * Campus Rover v2.0 — MPU6050 (GY-521) Diagnostic Test Sketch
 * Pure Wire.h implementation (Zero external library dependencies required!)
 * Baud Rate: 115200
 */

#include <Wire.h>

#define MPU_ADDR 0x68 // I2C address with AD0 connected to GND

// Gyro calibration offset
float gyroZ_offset = 0.0;
float yawAngle = 0.0;
unsigned long lastTime = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n==============================================");
  Serial.println("     CAMPUS ROVER v2.0 — MPU6050 TEST         ");
  Serial.println("==============================================");

  // Initialize I2C on GPIO 21 (SDA) and GPIO 22 (SCL)
  Wire.begin(21, 22);

  // Check connection to MPU6050
  Wire.beginTransmission(MPU_ADDR);
  byte error = Wire.endTransmission();

  if (error != 0) {
    Serial.println("\n[ERROR] MPU6050 not detected at 0x68!");
    Serial.println("Please check:");
    Serial.println(" 1. VCC -> 3V3, GND -> GND");
    Serial.println(" 2. SCL -> GPIO 22, SDA -> GPIO 21");
    Serial.println(" 3. AD0 -> GND");
    while (1) { delay(1000); }
  }

  Serial.println("[OK] MPU6050 detected at I2C address 0x68!");

  // Wake up MPU6050 (Register 0x6B = 0)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  // Calibrate Gyro (Keep rover still!)
  Serial.print("Calibrating Gyro (DO NOT MOVE THE ROVER)...");
  long sum = 0;
  for (int i = 0; i < 500; i++) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x47); // Gyro Z register high byte
    Wire.endTransmission(false);
    Wire.requestFrom(MPU_ADDR, 2, true);
    int16_t rawZ = (Wire.read() << 8) | Wire.read();
    sum += rawZ;
    delay(4);
  }
  gyroZ_offset = (float)sum / 500.0;
  Serial.println(" DONE!");
  Serial.printf("Gyro Z Offset: %.2f\n\n", gyroZ_offset);
  Serial.println("Rotate the rover on your desk to see live Yaw angle:\n");

  lastTime = millis();
}

void loop() {
  // Read raw Gyro Z (degrees/sec)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x47);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 2, true);
  int16_t rawZ = (Wire.read() << 8) | Wire.read();

  // Calculate elapsed time (dt) in seconds
  unsigned long now = millis();
  float dt = (now - lastTime) / 1000.0;
  lastTime = now;

  // Convert raw to deg/sec (FS_SEL = 0 -> sensitivity = 131.0 LSB / (deg/s))
  float gyroZ_rate = (rawZ - gyroZ_offset) / 131.0;

  // Integrate rate into total yaw angle
  // Noise deadband: ignore tiny drift below 0.15 deg/s
  if (abs(gyroZ_rate) > 0.15) {
    yawAngle += gyroZ_rate * dt;
  }

  // Print live heading to Serial Monitor
  Serial.printf("LIVE YAW HEADING: %6.1f deg | Rate: %5.1f deg/s\n", yawAngle, gyroZ_rate);

  delay(50); // 20 Hz update rate
}
