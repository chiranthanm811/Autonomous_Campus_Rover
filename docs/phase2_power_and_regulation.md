# Campus Rover v2.0 — Phase 2: Power Regulation & Voltage Dividers

**Phase Status:** **COMPLETED & VERIFIED**  
**Associated Hardware:** 11.1V 3S Li-Po Battery, LM2596 DC-DC Buck Converter, Resistor Voltage Dividers ($1\text{ k}\Omega$, $2\text{ k}\Omega$, $10\text{ k}\Omega$), XT60 Connector.

---

## 1. Power Architecture Overview

The Campus Rover relies on a split-voltage power architecture designed to isolate motor electrical noise from sensitive microcontrollers and sensors:

```
[ 11.1V 3S 2600 mAh Li-Po Battery ]
                 │
                 ├───> Direct to 2× BTS7960 Drivers (B+ / B- Power Terminals)
                 │
                 ├───> 10kΩ / 1kΩ Voltage Divider ───> ESP32 GPIO 32 (Battery Monitor ADC)
                 │
                 └───> LM2596 DC-DC Buck Converter (IN+ / IN-)
                                 │
                                 └───> Calibrated 5.05V Regulated Rail
                                                 │
                                                 ├───> ESP32 DevKit V1 (VIN pin)
                                                 ├───> 2× BTS7960 Driver Logic (VCC, R_EN, L_EN)
                                                 ├───> 4× HC-SR04 Ultrasonics (VCC)
                                                 ├───> 2× SG90 Radar Servos (VCC)
                                                 │
                                                 └───> ESP32 Onboard LDO (3.3V)
                                                                 │
                                                                 ├───> 4× IR Cliff Sensors (VCC)
                                                                 └───> MPU6050 6-DOF IMU (VCC)
```

---

## 2. Voltage Rails & Distribution Table

| Voltage Rail | Nominal Voltage | Source Module | Connected Components | Current Draw Range |
| :--- | :---: | :--- | :--- | :---: |
| **Raw Battery Rail** | $11.1\text{V}$ ($9.6\text{V}$–$12.6\text{V}$) | 3S Li-Po direct XT60 | 2× BTS7960 Motor Drivers (`B+`), LM2596 `IN+`, Battery sense top resistor | $0.2\text{A}$ idle, up to $6\text{A}$ stall |
| **Logic & Sensor Rail** | **$5.05\text{V}$ DC** | LM2596 Buck (`OUT+`) | ESP32 `VIN`, 4× HC-SR04 sonars, 2× SG90 servos, 2× BTS7960 logic (`VCC`, `R_EN`, `L_EN`) | $450\text{mA}$–$900\text{mA}$ peak |
| **Low-Voltage Sensor Rail** | **$3.3\text{V}$ DC** | ESP32 Onboard LDO (`3V3`) | 4× IR Cliff Sensors, MPU6050 6-DOF IMU | $\approx 60\text{mA}$ |
| **Common System Ground** | **$0\text{V}$ (Reference)** | Common Star Bus | All module grounds tied together | Common reference |

---

## 3. Voltage Divider Specifications & Engineering Calculations

Because the ESP32 GPIO pins are strictly rated for a maximum of **$3.3\text{V}$**, voltage dividers are essential for protection:

### A. 4× Ultrasonic ECHO Voltage Dividers ($5\text{V} \rightarrow 3.33\text{V}$)
The HC-SR04 ultrasonic sensors run on $5.05\text{V}$ and output a $5\text{V}$ pulse on their `ECHO` pin. Feeding $5\text{V}$ directly into an ESP32 GPIO would damage the internal silicon protection diodes.

* **Top Resistor ($R_1$):** $1\text{ k}\Omega$ (connected from HC-SR04 `ECHO` pin to Node X)
* **Bottom Resistor ($R_2$):** $2\text{ k}\Omega$ (connected from Node X to Common Ground)
* **Divider Formula:**
  $$V_{\text{ESP32}} = V_{\text{ECHO}} \times \frac{R_2}{R_1 + R_2} = 5.0\text{V} \times \frac{2000}{1000 + 2000} = 3.33\text{V}$$
* **Node X connects to:**
  * Front Sonar Echo $\rightarrow$ **GPIO 18**
  * Rear Sonar Echo $\rightarrow$ **GPIO 19**
  * Left Sonar Echo $\rightarrow$ **GPIO 16**
  * Right Sonar Echo $\rightarrow$ **GPIO 17**

### B. Battery Voltage Monitor Divider ($12.6\text{V} \rightarrow 1.145\text{V}$)
Allows the ESP32 internal 12-bit ADC (GPIO 32) to measure battery health across the full discharge curve ($9.6\text{V}$ to $12.6\text{V}$) safely below the $3.3\text{V}$ maximum.

* **Top Resistor ($R_1$):** $10\text{ k}\Omega$ (connected from Battery (+) to Node Y)
* **Bottom Resistor ($R_2$):** $1\text{ k}\Omega$ (connected from Node Y to Common Ground)
* **Divider Formula:**
  $$V_{\text{ADC}} = V_{\text{BATT}} \times \frac{R_2}{R_1 + R_2} = 12.6\text{V} \times \frac{1000}{10000 + 1000} = 1.145\text{V}$$
* **Firmware Multiplication Factor:**
  $$\text{Multiplier} = \frac{R_1 + R_2}{R_2} = \frac{10000 + 1000}{1000} = 11.0\times$$
* **Node Y connects to:** ESP32 **GPIO 32**

---

## 4. LM2596 Calibration Procedure (Verified)

1. Connect the 11.1V battery to the LM2596 `IN+` and `IN-` screw terminals.
2. Place a digital multimeter in DC Voltage mode across `OUT+` and `OUT-`.
3. Rotate the brass multi-turn potentiometer screw counter-clockwise until the output reads exactly **$5.05\text{V}$** (the extra $0.05\text{V}$ accounts for wire drop under servo load).
4. Verify that the output remains stable at $5.05\text{V}$ before connecting to the ESP32 `VIN` pin.

---

## 5. Verification Checklist

- [x] LM2596 Buck Converter calibrated to exactly $5.05\text{V}$ DC.
- [x] Common Ground tied across Battery (-), Buck `OUT-`, ESP32 `GND`, and Motor Driver `GND`.
- [x] All 4 Ultrasonic Echo lines protected with $1\text{k}\Omega / 2\text{k}\Omega$ dividers ($3.33\text{V}$ measured on oscilloscope/meter).
- [x] Battery ADC sense divider ($10\text{k}\Omega / 1\text{k}\Omega$) verified with multimeter on GPIO 32.
- [x] Direct XT60 connector tested for clean power insertion (no toggle switch needed).
