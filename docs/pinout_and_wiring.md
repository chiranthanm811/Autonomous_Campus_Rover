# Campus Rover v2.0 — Pinout & Wiring Master Reference

## 1. Power Distribution Rails

| Voltage Rail | Source | Feeds Which Components |
| :--- | :--- | :--- |
| **11.1V Raw Rail** | 3S Li-Po Battery (Direct Plug) | • 2× BTS7960 Drivers (`B+`)<br>• LM2596 Buck (`IN+`)<br>• $10\text{ k}\Omega$ Resistor (Battery Sense) |
| **5.05V Regulated Rail** | LM2596 Buck (`OUT+`) | • ESP32 (`VIN` pin)<br>• 4× HC-SR04 Sonars (`VCC`)<br>• 2× SG90 Servos (`VCC` - Red wires)<br>• 2× BTS7960 Drivers (`VCC`, `R_EN`, `L_EN`) |
| **3.3V Sensor Rail** | ESP32 **`3V3`** pin | • 4× IR Cliff Sensors (`VCC`)<br>• MPU6050 (`VCC` - when installed) |
| **Common GND Rail** | All GNDs tied together | • Battery (-)<br>• Buck Converter `OUT-`<br>• ESP32 `GND`<br>• Both BTS7960 `GND` & `B-`<br>• All 4 Sonars `GND`<br>• Both Servos `GND`<br>• All 4 IRs `GND`<br>• $1\text{ k}\Omega$ Sense Resistor GND |

---

## 2. Master Conflict-Free ESP32 Pinout Table

| ESP32 Pin | Connected Component | Signal Type | Direction / Voltage |
| :--- | :--- | :--- | :--- |
| **`VIN`** | Buck Converter `OUT +` | Power In | 5.05V DC |
| **`GND`** | Common Ground Rail | Ground | 0V |
| **`3V3`** | 4× IR Cliff Sensors `VCC` | Power Out | 3.3V DC |
| **`GPIO 0`** | Built-in BOOT Button | Digital Input | 3.3V (Internal Pull-Up) |
| **`GPIO 2`** | Left Sonar `TRIG` | Digital Output | 3.3V Trigger Pulse |
| **`GPIO 4`** | Rear Sonar `TRIG` | Digital Output | 3.3V Trigger Pulse |
| **`GPIO 5`** | Front Sonar `TRIG` | Digital Output | 3.3V Trigger Pulse |
| **`GPIO 12`**| Front Servo Signal | PWM Output | 50Hz Servo Signal (5.05V Power) |
| **`GPIO 13`**| **EMPTY / FREE** | — | Reserved |
| **`GPIO 14`**| **EMPTY / FREE** | — | Reserved |
| **`GPIO 15`**| Right Sonar `TRIG` | Digital Output | 3.3V Trigger Pulse |
| **`GPIO 16`**| Left Sonar `ECHO` | Digital Input | 3.3V (via 1k/2k divider) |
| **`GPIO 17`**| Right Sonar `ECHO` | Digital Input | 3.3V (via 1k/2k divider) |
| **`GPIO 18`**| Front Sonar `ECHO` | Digital Input | 3.3V (via 1k/2k divider) |
| **`GPIO 19`**| Rear Sonar `ECHO` | Digital Input | 3.3V (via 1k/2k divider) |
| **`GPIO 21`**| MPU6050 `SDA` | I2C Data | 3.3V (Reserved for MPU) |
| **`GPIO 22`**| MPU6050 `SCL` | I2C Clock | 3.3V (Reserved for MPU) |
| **`GPIO 23`**| Rear Servo Signal | PWM Output | 50Hz Servo Signal (5.05V Power) |
| **`GPIO 25`**| Right Driver `RPWM` | PWM Output | Right Motors Forward (25% max) |
| **`GPIO 26`**| Left Driver `RPWM` | PWM Output | Left Motors Forward (25% max) |
| **`GPIO 27`**| Left Driver `LPWM` | PWM Output | Left Motors Reverse (25% max) |
| **`GPIO 32`**| Battery Monitor ADC | Analog Input | 0.8V–1.15V (via 10k/1k divider) |
| **`GPIO 33`**| Right Driver `LPWM` | PWM Output | Right Motors Reverse (25% max) |
| **`GPIO 34`**| Front-Left IR `D0` | Digital Input | 3.3V Cliff Signal |
| **`GPIO 35`**| Front-Right IR `D0` | Digital Input | 3.3V Cliff Signal |
| **`GPIO 36`**| Rear-Left IR `D0` | Digital Input | 3.3V Cliff Signal |
| **`GPIO 39`**| Rear-Right IR `D0` | Digital Input | 3.3V Cliff Signal |

---

## 3. Voltage Divider Configurations

### A. 4× Ultrasonic ECHO Dividers (5V $\rightarrow$ 3.3V)
* **$R_1$:** $1\text{ k}\Omega$ (From Sensor ECHO pin)
* **$R_2$:** $2\text{ k}\Omega$ (To Common GND)
* **Node X (Between $R_1$ and $R_2$):** Connects to ESP32 GPIO.

### B. Battery ADC Monitor Divider (12.6V $\rightarrow$ 1.15V)
* **$R_1$:** $10\text{ k}\Omega$ (From Battery +)
* **$R_2$:** $1\text{ k}\Omega$ (To Common GND)
* **Middle Node:** Connects to ESP32 GPIO 32. Multiplier = $11.0\times$.
