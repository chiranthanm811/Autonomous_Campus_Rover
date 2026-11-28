# Campus Rover v2.0 — Phase 3: Signal Wiring & Master Pinout

**Phase Status:** **COMPLETED & VERIFIED**  
**Associated Hardware:** ESP32 DevKit V1 (30-pin), 2× BTS7960 Motor Drivers, 4× HC-SR04 Ultrasonics, 2× SG90 Servos, 4× IR Cliff Sensors, MPU6050 (GY-521), Resistor Dividers.

---

## 1. Master Conflict-Free Pinout Map

Every single GPIO on the ESP32 DevKit V1 has been assigned to avoid hardware boot-strapping conflicts, internal SPI flash pins, and input-only restrictions:

| ESP32 Pin | Connected Hardware | Signal / Wire Color | Direction | Logic Level | Verification State |
| :--- | :--- | :--- | :---: | :---: | :---: |
| **`VIN`** | Buck `OUT+` | Master Power Input | Power In | 5.05V DC | VERIFIED |
| **`GND`** | Common Ground Bus | System Reference GND | 0V | 0V | VERIFIED |
| **`3V3`** | 4× IR Sensors + MPU6050 | Low-Voltage Sensor Rail | Power Out | 3.3V DC | VERIFIED |
| **`GPIO 0`** | Built-in `BOOT` Button | User Button / E-Stop / Tare | In | 3.3V (Pull-Up) | VERIFIED |
| **`GPIO 2`** | Left Sonar `TRIG` | Left ultrasonic pulse trigger | Out | 3.3V Logic | VERIFIED |
| **`GPIO 4`** | Rear Sonar `TRIG` | Rear ultrasonic pulse trigger | Out | 3.3V Logic | VERIFIED |
| **`GPIO 5`** | Front Sonar `TRIG` | Front ultrasonic pulse trigger | Out | 3.3V Logic | VERIFIED |
| **`GPIO 12`**| Front Servo Signal | 50 Hz PWM Pan Control | Out | 3.3V PWM (5V Pwr) | VERIFIED |
| **`GPIO 13`**| **RESERVED / SPARE** | Free pin for future expansion | — | — | SPARE |
| **`GPIO 14`**| **RESERVED / SPARE** | Free pin for future expansion | — | — | SPARE |
| **`GPIO 15`**| Right Sonar `TRIG` | Right ultrasonic pulse trigger | Out | 3.3V Logic | VERIFIED |
| **`GPIO 16`**| Left Sonar `ECHO` | Left distance return pulse | In | 3.3V (via 1k/2k) | VERIFIED |
| **`GPIO 17`**| Right Sonar `ECHO` | Right distance return pulse | In | 3.3V (via 1k/2k) | VERIFIED |
| **`GPIO 18`**| Front Sonar `ECHO` | Front distance return pulse | In | 3.3V (via 1k/2k) | VERIFIED |
| **`GPIO 19`**| Rear Sonar `ECHO` | Rear distance return pulse | In | 3.3V (via 1k/2k) | VERIFIED |
| **`GPIO 21`**| MPU6050 `SDA` | I2C Serial Data Bus | Bidirectional | 3.3V Logic | VERIFIED |
| **`GPIO 22`**| MPU6050 `SCL` | I2C Serial Clock Bus | Out | 3.3V Logic | VERIFIED |
| **`GPIO 23`**| Rear Servo Signal | 50 Hz PWM Pan Control | Out | 3.3V PWM (5V Pwr) | VERIFIED |
| **`GPIO 25`**| Right Driver `RPWM` | Right Motor Forward PWM | Out | 3.3V PWM (25% max) | VERIFIED |
| **`GPIO 26`**| Left Driver `RPWM` | Left Motor Forward PWM | Out | 3.3V PWM (25% max) | VERIFIED |
| **`GPIO 27`**| Left Driver `LPWM` | Left Motor Reverse PWM | Out | 3.3V PWM (25% max) | VERIFIED |
| **`GPIO 32`**| Battery Monitor ADC | Battery voltage sense node | Analog In | 0.8V–1.15V | VERIFIED |
| **`GPIO 33`**| Right Driver `LPWM` | Right Motor Reverse PWM | Out | 3.3V PWM (25% max) | VERIFIED |
| **`GPIO 34`**| Front-Left IR `D0` | FL Cliff edge detection | In (Input-Only) | 3.3V Digital | VERIFIED |
| **`GPIO 35`**| Front-Right IR `D0`| FR Cliff edge detection | In (Input-Only) | 3.3V Digital | VERIFIED |
| **`GPIO 36`**| Rear-Left IR `D0` | RL Cliff edge detection | In (Input-Only) | 3.3V Digital | VERIFIED |
| **`GPIO 39`**| Rear-Right IR `D0` | RR Cliff edge detection | In (Input-Only) | 3.3V Digital | VERIFIED |

---

## 2. BTS7960 Dual 43A Driver Wiring

The two BTS7960 H-bridge motor drivers are wired to isolate motor high currents from ESP32 logic:

### Left Motor Driver (Controls 2 Left 1000 RPM Motors in Parallel)
* `B+` $\rightarrow$ 11.1V Raw Battery Rail
* `B-` $\rightarrow$ Battery Negative (Common Ground)
* `M+` and `M-` $\rightarrow$ Left Motor Pair
* `VCC` $\rightarrow$ 5.05V Regulated Rail
* `GND` $\rightarrow$ Common Ground Bus
* `R_EN` and `L_EN` $\rightarrow$ Jumpered directly to 5.05V (permanently enabled)
* `RPWM` $\rightarrow$ **GPIO 26** (Forward Speed PWM)
* `LPWM` $\rightarrow$ **GPIO 27** (Reverse Speed PWM)

### Right Motor Driver (Controls 2 Right 1000 RPM Motors in Parallel)
* `B+` $\rightarrow$ 11.1V Raw Battery Rail
* `B-` $\rightarrow$ Battery Negative (Common Ground)
* `M+` and `M-` $\rightarrow$ Right Motor Pair
* `VCC` $\rightarrow$ 5.05V Regulated Rail
* `GND` $\rightarrow$ Common Ground Bus
* `R_EN` and `L_EN` $\rightarrow$ Jumpered directly to 5.05V (permanently enabled)
* `RPWM` $\rightarrow$ **GPIO 25** (Forward Speed PWM)
* `LPWM` $\rightarrow$ **GPIO 33** (Reverse Speed PWM)

---

## 3. MPU6050 6-DOF IMU Wiring

The MPU6050 (GY-521 breakout) communicates via hardware I2C:
* `VCC` $\rightarrow$ ESP32 **`3V3`** pin (or 5V if breakout has onboard 3.3V regulator)
* `GND` $\rightarrow$ Common Ground
* `SCL` $\rightarrow$ **GPIO 22**
* `SDA` $\rightarrow$ **GPIO 21**
* `AD0` $\rightarrow$ Tied to **GND** (sets I2C address to `0x68`)
* `INT` $\rightarrow$ Unconnected (not needed; polling in 100 Hz loop)
