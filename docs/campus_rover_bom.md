# Campus Rover v2.0 — Final Bill of Materials (BOM)

**Configuration:** Single-Board MDF Chassis ($260 \times 200\text{ mm}$, $5\text{ mm}$–$6\text{ mm}$ thickness)  
**Drive Train:** 4WD 12V 1000 RPM Johnson Geared DC Motors with 2× BTS7960 (43A) Drivers  
**Controller:** ESP32 DevKit V1 (with Onboard BOOT Button for Mode / E-Stop)  
**Sensors:** 4× HC-SR04 Ultrasonics, 2× SG90 Servos, 4× IR Cliff Sensors (90° downward), MPU6050 Gyro/Accel (GY-521)  
**Power:** 11.1V 3S 2600 mAh Li-Po Battery (Direct XT60/T-plug) + LM2596 Buck Converter (calibrated to 5.05V)

---

### 1. Compute & Inertial Measurement

| # | Component | Qty | Key Specification | Purpose / Function | Verified Status |
| :-: | :--- | :-: | :--- | :--- | :---: |
| **1** | **ESP32 DevKit V1** | 1 | 30-pin or 38-pin (240 MHz Dual-Core) | Master controller (100 Hz reflexes + Wi-Fi UDP server) | **VERIFIED** |
| **2** | **MPU6050 IMU Module** | 1 | GY-521 (6-DOF Gyro + Accel, I2C address `0x68`) | Closed-loop 90°/180° turns & gyro compass heading lock | **VERIFIED & HEALTHY** |
| **3** | **Onboard BOOT Button** | 1 | Built-in on ESP32 (GPIO 0 with internal pull-up) | Hardware E-stop / Gyro zero calibration / Reset trigger | **VERIFIED** |

*(Note: 0.96" OLED display and external tactile push button were removed to simplify wiring and reduce power consumption).*

---

### 2. High-Power Drive Train (Johnson + BTS7960)

| # | Component | Qty | Key Specification | Purpose / Function | Verified Status |
| :-: | :--- | :-: | :--- | :--- | :---: |
| **4** | **12V Johnson Geared Motors** | 4 | **1000 RPM, 12V DC (6 mm output shaft)** | 4WD locomotion (Capped at 25% PWM in firmware) | **MOUNTED** |
| **5** | **BTS7960 Motor Drivers** | 2 | **43A High-Power H-Bridge Modules** | 1 module for Left pair, 1 module for Right pair | **WIRED** |
| **6** | **37 mm Johnson Motor Brackets**| 4 | Heavy-duty circular metal clamp brackets with screws | Clamps Johnson motor bodies underneath the MDF chassis | **MOUNTED** |
| **7** | **Rubber Wheels** | 4 | **$7\text{ cm}$ diameter $\times 4\text{ cm}$ width** | High-traction rubber tyres sized for skid-steering | **MOUNTED** |
| **8** | **6 mm Wheel Shaft Couplings** | 4 | **6 mm bore with set screws / hex adapter** | Locks wheels directly to the 6 mm motor shaft flats | **MOUNTED** |

---

### 3. Sensors & Scanning Mechanisms

| # | Component | Qty | Key Specification | Purpose / Function | Verified Status |
| :-: | :--- | :-: | :--- | :--- | :---: |
| **9** | **HC-SR04 Ultrasonic Sensors** | 4 | 5V Ultrasonic Transceivers (2 cm–400 cm) | Obstacle detection & corridor wall tracking (F, R, L, R) | **VERIFIED** |
| **10** | **SG90 Micro Servos** | 2 | 9g micro servos (50 Hz PWM) | Active panning ($\pm 45^\circ$) for Front and Rear sonars | **VERIFIED** |
| **11** | **Servo-to-Sonar Brackets** | 2 | Elevated pan brackets (~110 mm height) | Mounts HC-SR04 sonars onto the SG90 servo horns | **MOUNTED** |
| **12** | **Fixed Lateral Sonar Brackets** | 2 | 90° right-angle brackets (~75 mm height) | Holds Left & Right sonars flat for wall tracking | **MOUNTED** |
| **13** | **IR Cliff / Drop Sensors** | 4 | TCRT5000 or standard 3-pin IR reflection | Corner drop-off & staircase detection (FL, FR, RL, RR) | **VERIFIED** |
| **14** | **Corner IR Mounts** | 4 | 90° straight downward mounts (20 mm above floor) | Points IR beam directly down at floor edge | **MOUNTED** |

---

### 4. Power & Voltage Regulation

| # | Component | Qty | Key Specification | Purpose / Function | Verified Status |
| :-: | :--- | :-: | :--- | :--- | :---: |
| **15** | **11.1V 3S Li-Po Battery** | 1 | **3S (11.1V–12.6V), 2600 mAh** (XT60 or T-Plug) | Main high-current power source for entire rover | **CONFIRMED** |
| **16** | **LM2596 Buck Converter** | 1 | DC-DC Step-Down (calibrated to **5.05V**) | Drops 11.1V $\rightarrow$ 5.05V for ESP32, Servos, Sonars, BTS logic | **VERIFIED (5.05V)** |
| **17** | **Battery Connector Pigtail** | 1 | XT60 (or T-Connector) male plug with 14 AWG wire| Connects Li-Po directly to power rails (Direct Plug/Unplug)| **WIRED** |

*(Note: Mechanical toggle switch omitted; system turns ON/OFF via direct battery connector plug).*

---

### 5. Resistors, Prototyping & Wiring

| # | Component | Qty | Key Specification | Purpose / Function | Verified Status |
| :-: | :--- | :-: | :--- | :--- | :---: |
| **18** | **$1\text{ k}\Omega$ Resistors** | 4 | 1/4W Metal Film Resistors | Top half of 4× Sonar 5V $\rightarrow$ 3.3V ECHO dividers | **VERIFIED** |
| **19** | **$2\text{ k}\Omega$ (or $2.2\text{ k}\Omega$) Resistors** | 4 | 1/4W Metal Film Resistors | Bottom half of 4× Sonar ECHO dividers | **VERIFIED** |
| **20** | **$10\text{ k}\Omega$ Resistor** | 1 | 1/4W Metal Film (Brown-Black-Orange) | Top resistor of Battery ADC divider (11.1V $\rightarrow$ GPIO 32) | **WIRED** |
| **21** | **$1\text{ k}\Omega$ Resistor** | 1 | 1/4W Metal Film (Brown-Black-Red) | Bottom resistor of Battery ADC divider (Multiplier = $11\times$)| **WIRED** |
| **22** | **Perfboard / Stripboard** | 1 | $5\text{ cm} \times 7\text{ cm}$ (or mini solderless breadboard)| Power distribution rails, dividers, and common ground | **WIRED** |
| **23** | **Dupont Jumper Wires** | 1 pack | M-to-F, F-to-F, M-to-M (20 cm) | Signal wiring between ESP32, sensors, and drivers | **WIRED** |
| **24** | **16–18 AWG Thick Hookup Wire**| 2 m | Heavy Red and Black stranded wire | High-current lines (Battery $\rightarrow$ BTS7960 $\rightarrow$ Motors) | **WIRED** |

---

### 6. Chassis & Mechanical Hardware

| # | Component | Qty | Key Specification | Purpose / Function | Verified Status |
| :-: | :--- | :-: | :--- | :--- | :---: |
| **25** | **Single MDF Base Plate** | 1 | **$26.0\text{ cm} \times 20.0\text{ cm}$ ($5\text{ mm}$–$6\text{ mm}$ thick)** | Main structural single-board chassis | **BUILT** |
| **26** | **Velcro Cinch Strap** | 1 | $\approx 25\text{ cm} \times 2\text{ cm}$ with metal/plastic ring | Fastens 11.1V 2600mAh Li-Po rigidly to the board center | **MOUNTED** |
| **27** | **Anti-Vibration Foam Tape** | 1 strip | High-density EVA double-sided foam | Isolates MPU6050 from chassis motor vibrations | **MOUNTED** |
| **28** | **M3 Machine Screws & Nuts** | 30+ | M3 $\times 10\text{ mm}$ and M3 $\times 15\text{ mm}$ | Fastens 37mm brackets, BTS7960 modules, and perfboard | **MOUNTED** |
| **29** | **M3 Nylon Standoffs** | 8 | $10\text{ mm}$ to $15\text{ mm}$ female-to-female | Elevates ESP32 and perfboard safely off the MDF board | **MOUNTED** |
