# Campus Rover v2.0 — Phase 1 Mechanical Blueprint & Drill Guide (Single-Board Edition)

## 1. Chassis Architecture Overview

* **Form Factor:** Heavy-duty Single-Board MDF Chassis.
* **Dimensions:** **$26.0\text{ cm} \times 20.0\text{ cm}$** ($260\text{ mm} \times 200\text{ mm}$).
* **Material Thickness:** **$5\text{ mm}$ to $6\text{ mm}$ MDF** (rigid base to support 4× Johnson motors and 2× BTS7960 heatsinks).
* **Drive Train:** 4× 12V 1000 RPM Johnson Geared DC Motors mounted underneath using 37mm circular metal clamp brackets.
* **Motor Drivers:** 2× BTS7960 (43A) High-Power H-Bridge Modules mounted on top of the rear deck.
* **Wheelbase Geometry:**
  * Axle-to-Axle Wheelbase ($L$): **$190\text{ mm}$**.
  * Center-to-Center Track Width ($W$): **$235\text{ mm}$**.
  * Aspect Ratio ($L/W$): **$0.81$** ($< 1.0$), ensuring smooth zero-radius skid-steer turns without motor stall.

---

## 2. 2D Coordinate & Drilling Template (Top View)

```
        FRONT (Direction of Travel)
   [IR_FL]                                          [IR_FR]
   (5, 255)                                         (195, 255)
   +-------------------------------------------------------------+
   |   [Front SG90 Servo + Front HC-SR04 Ultrasonic (Elevated)]   |  Y = 260 mm
   |                                                             |
   |   +-----------------------+     +-----------------------+   |
   |   |   ESP32 DevKit V1     |     |   0.96" OLED Display  |   |  Y = 190 to 230 mm
   |   |   (On mini-perfboard) |     |   (128x64 I2C)        |   |
   |   +-----------------------+     +-----------------------+   |
   |                                       [Push Button]         |  Y = 175 mm
   |                                                             |
   |   [Left Sonar]         +---------------+       [Right Sonar]|  Y = 130 mm
   |   Fixed 90°            | 11.1V 3S LiPo |       Fixed 90°    |
   |                        | Battery       |                    |
   |                        | [MPU6050]     |                    |
   |                        +---------------+                    |
   |                                                             |
   |   (O) Feedthrough                       (O) Feedthrough     |  Y = 100 mm (6mm holes)
   |   +-----------------+                   +-----------------+   |
   |   |  BTS7960 (43A)  |   [LM2596 Buck]   |  BTS7960 (43A)  |   |  Y = 40 to 90 mm
   |   |  LEFT MOTORS    |   (5.05V Rail)    |  RIGHT MOTORS   |   |
   |   +-----------------+                   +-----------------+   |
   |                                           [Toggle Switch]   |  Y = 20 mm
   |   [Rear SG90 Servo + Rear HC-SR04 Ultrasonic (Elevated)]    |  Y = 0 mm
   +-------------------------------------------------------------+
   [IR_RL]                                          [IR_RR]
   (5, 5)                                           (195, 5)
        REAR
```

### Exact Coordinate Reference Table (Origin = Bottom-Left Corner `[0,0]`)

| Item | Identifier | Placement | X Coordinate | Y Coordinate | Mounting / Hole Type |
| :--- | :--- | :--- | :---: | :---: | :--- |
| **Front-Left Johnson Motor** | `M_FL` | Underneath | $20\text{ mm}$ | $225\text{ mm}$ (axle) | 37 mm Clamp bracket (2× 3.5 mm M3 holes) |
| **Front-Right Johnson Motor** | `M_FR` | Underneath | $180\text{ mm}$ | $225\text{ mm}$ (axle) | 37 mm Clamp bracket (2× 3.5 mm M3 holes) |
| **Rear-Left Johnson Motor** | `M_RL` | Underneath | $20\text{ mm}$ | $35\text{ mm}$ (axle) | 37 mm Clamp bracket (2× 3.5 mm M3 holes) |
| **Rear-Right Johnson Motor** | `M_RR` | Underneath | $180\text{ mm}$ | $35\text{ mm}$ (axle) | 37 mm Clamp bracket (2× 3.5 mm M3 holes) |
| **Left Wire Feedthrough** | `FEED_L` | Board Thru | $30\text{ mm}$ | $100\text{ mm}$ | $6\text{ mm}$ drill hole for motor power wires |
| **Right Wire Feedthrough** | `FEED_R` | Board Thru | $170\text{ mm}$ | $100\text{ mm}$ | $6\text{ mm}$ drill hole for motor power wires |
| **Left BTS7960 Module** | `DRV_L` | Top surface | $15\text{ to } 65\text{ mm}$ | $40\text{ to } 90\text{ mm}$ | 4× M3 standoff mounting holes ($45 \times 45\text{ mm}$ pitch) |
| **Right BTS7960 Module**| `DRV_R` | Top surface | $135\text{ to } 185\text{ mm}$| $40\text{ to } 90\text{ mm}$ | 4× M3 standoff mounting holes ($45 \times 45\text{ mm}$ pitch) |
| **Battery Tie-Down Slots**| `BATT_SLOT`| Board Thru | $75\text{ mm}$ & $125\text{ mm}$ | $90\text{ mm}$ & $140\text{ mm}$| 4× slots ($25\text{ mm} \times 3\text{ mm}$) for velcro straps |
| **MPU6050 Gyro/Accel** | `IMU` | Top surface | $100\text{ mm}$ (Center) | $165\text{ mm}$ | Anti-vibration EVA foam tape on centerline |
| **ESP32 & Perfboard** | `MCU` | Top surface | $25\text{ to } 85\text{ mm}$ | $185\text{ to } 235\text{ mm}$| 4× M3 nylon standoffs (10 mm height) |
| **0.96" OLED Display** | `OLED` | Top surface | $130\text{ to } 165\text{ mm}$| $195\text{ to } 230\text{ mm}$| 4× M2 screws on riser/standoffs |
| **Tactile Push Button** | `SW_BTN`| Top surface | $145\text{ mm}$ | $175\text{ mm}$ | Perfboard socket or bezel mount |
| **Buck Converter** | `BUCK` | Top surface | $85\text{ to } 115\text{ mm}$ | $20\text{ to } 50\text{ mm}$ | 2× M3 screws / nylon standoffs |
| **Power Toggle Switch** | `SW_PWR`| Top surface | $160\text{ mm}$ | $20\text{ mm}$ | Panel-mount hole (typically 6 mm or 12 mm) |
| **Front Sonar + Servo** | `SONAR_F` | Top center | $100\text{ mm}$ | $260\text{ mm}$ | Elevated bracket, 110 mm above floor |
| **Rear Sonar + Servo** | `SONAR_R` | Top center | $100\text{ mm}$ | $0\text{ mm}$ | Elevated bracket, 110 mm above floor |
| **Left Sonar (Fixed)** | `SONAR_L` | Left edge | $0\text{ mm}$ | $130\text{ mm}$ | 90° bracket, 75 mm above floor (clear of wheels) |
| **Right Sonar (Fixed)**| `SONAR_R_S`| Right edge | $200\text{ mm}$ | $130\text{ mm}$ | 90° bracket, 75 mm above floor (clear of wheels) |
| **FL Corner Cliff IR** | `IR_FL` | FL Corner | $5\text{ mm}$ | $255\text{ mm}$ | 45° downward bracket, 25 mm above floor |
| **FR Corner Cliff IR** | `IR_FR` | FR Corner | $195\text{ mm}$ | $255\text{ mm}$ | 45° downward bracket, 25 mm above floor |
| **RL Corner Cliff IR** | `IR_RL` | RL Corner | $5\text{ mm}$ | $5\text{ mm}$ | 45° downward bracket, 25 mm above floor |
| **RR Corner Cliff IR** | `IR_RR` | RR Corner | $195\text{ mm}$ | $5\text{ mm}$ | 45° downward bracket, 25 mm above floor |

---

## 3. Master Conflict-Free GPIO Pinout

| Subsystem | Signal Name | ESP32 GPIO | Electrical Connection & Notes |
| :--- | :--- | :---: | :--- |
| **Left Motors (BTS7960)** | `L_RPWM` | **26** | Forward PWM (0–25% capped) |
| | `L_LPWM` | **27** | Reverse PWM (0–25% capped) |
| **Right Motors (BTS7960)** | `R_RPWM` | **25** | Forward PWM (0–25% capped) |
| | `R_LPWM` | **33** | Reverse PWM (0–25% capped) |
| **I2C Bus (Shared)** | `SDA` | **21** | Shared by **MPU6050** (`0x68`) + **0.96" OLED** (`0x3C`) |
| | `SCL` | **22** | Shared by **MPU6050** (`0x68`) + **0.96" OLED** (`0x3C`) |
| **User Push Button** | `SW_BTN` | **0** | Internal pull-up; pulls to GND when pressed |
| **Front Ultrasonic** | `TRIG_F` | **5** | Direct 3.3V trigger |
| | `ECHO_F` | **18** | **Via $1\text{k}\Omega / 2\text{k}\Omega$ voltage divider** (5V $\rightarrow$ 3.3V) |
| **Rear Ultrasonic** | `TRIG_R` | **4** | Direct 3.3V trigger |
| | `ECHO_R` | **19** | **Via $1\text{k}\Omega / 2\text{k}\Omega$ voltage divider** (5V $\rightarrow$ 3.3V) |
| **Left Ultrasonic** | `TRIG_L` | **2** | Direct 3.3V trigger |
| | `ECHO_L` | **16** | **Via $1\text{k}\Omega / 2\text{k}\Omega$ voltage divider** (5V $\rightarrow$ 3.3V) |
| **Right Ultrasonic** | `TRIG_R_S`| **15** | Direct 3.3V trigger |
| | `ECHO_R_S`| **17** | **Via $1\text{k}\Omega / 2\text{k}\Omega$ voltage divider** (5V $\rightarrow$ 3.3V) |
| **Front SG90 Servo** | `SIG_F` | **12** | PWM signal (Servo VCC $\rightarrow$ 5.05V Buck) |
| **Rear SG90 Servo** | `SIG_R` | **23** | PWM signal (Servo VCC $\rightarrow$ 5.05V Buck) |
| **FL Corner Cliff IR**| `IR_FL` | **34** | 3.3V logic (Input-only pin) |
| **FR Corner Cliff IR**| `IR_FR` | **35** | 3.3V logic (Input-only pin) |
| **RL Corner Cliff IR**| `IR_RL` | **36** | 3.3V logic (Input-only pin) |
| **RR Corner Cliff IR**| `IR_RR` | **39** | 3.3V logic (Input-only pin) |

---

## 4. Physical Assembly & Drill Sequence

1. **Cut Board:** Cut MDF cleanly to $260\text{ mm} \times 200\text{ mm}$. Check corners with a square.
2. **Mark Holes:** Using a fine marker and steel ruler, mark:
   * Front and Rear Axle lines ($Y = 225\text{ mm}$ and $Y = 35\text{ mm}$).
   * 4× 37mm Johnson motor clamp screw locations.
   * 2× 6mm wire feedthrough holes at $(30, 100)$ and $(170, 100)$.
   * Battery strap slots and standoff locations.
3. **Drill:**
   * Drill 3.5 mm holes for M3 mounting bolts.
   * Drill 6.0 mm holes for wire pass-throughs.
   * Cut 3 mm battery strap slots.
4. **Mount Motors & Couplings:**
   * Bolt 37mm clamp brackets tightly underneath.
   * Attach 6mm shaft couplings to Johnson motor shafts and tighten set screws onto the shaft flats.
   * Fit 70mm rubber wheels. Spin wheels by hand to confirm zero chassis rubbing.
5. **Mount Top Electronics:**
   * Mount 2× BTS7960 modules with M3 standoffs on rear left/right positions.
   * Mount LM2596 buck converter in the center rear.
   * Fasten 11.1V battery with velcro strap.
   * Attach MPU6050 on anti-vibration foam at $(100, 165)$.
   * Install ESP32 perfboard, OLED display, and push button in the front console zone.
6. **Pass Motor Wires:**
   * Run motor wires up through the 6mm feedthrough holes directly into the BTS7960 screw terminals (`M+` and `M-`).
