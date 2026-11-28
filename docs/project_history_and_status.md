# Campus Rover v2.0 — Master Project History & Build Status Log

**Project:** Campus Rover v2.0  
**Last Updated:** November 28, 2026  
**Status:** **Phases 1–4 COMPLETE & VERIFIED. Phase 5 IN PROGRESS (Forward drive & elevated wheel polarity verified; tuning reverse/turns/heading hold).**

---

## 1. Executive Roadmap Summary

| Phase | Milestone Description | Status | Verification Evidence |
| :---: | :--- | :---: | :--- |
| **Phase 1** | **Mechanical Chassis Build** | **DONE** | Single-board MDF ($26 \times 20\text{ cm}$), 4× Johnson motors underneath via 37mm clamps, 6mm couplings, 70mm rubber wheels, 3D-printed sonar/servo mounts. |
| **Phase 2** | **Power Regulation & Voltage Dividers** | **DONE** | LM2596 calibrated to 5.05V, 4× Sonar ECHO dividers ($1\text{k}/2\text{k}$), Battery monitor divider ($10\text{k}/1\text{k}$), Common GND. |
| **Phase 3** | **Signal Wiring & GPIO Mapping** | **DONE** | All 4 Ultrasonics, 2 Servos, 4 Cliff IRs, 2× BTS7960 drivers, MPU6050 I2C, and BOOT button wired per master pinout. |
| **Phase 4** | **Subsystem Bench Smoke Tests** | **DONE** | All sensors tested live in Serial Monitor: Sonars, Servo radar sweeps, Cliff detection, MPU6050 silicon ID & Gyro/Accel. |
| **Phase 5** | **ESP32 Master Reflex & UDP Firmware** | **IN PROGRESS** | Wi-Fi UDP server @ 20 Hz working; 4 wheels verified spinning forward in air; forward floor drive working; tuning reverse PWM, turns & gyro hold next. |
| **Phase 6** | **Python Map Builder & Navigation Engine**| PENDING | Laptop WASD map graph generation (`floor_map.json`), Option A Junction Bookmarks, A* path planning. |
| **Phase 7** | **Flask Mobile Web App & QR Code** | PENDING | Mobile web UI, QR code dispatching, live progress telemetry, HTML5 Web Speech voice alerts. |

---

## 2. Key Engineering Decisions & Hardware Modifications

Throughout the build, several critical real-world engineering adjustments were made to improve reliability and cost:

1. **Drive Train Upgrade to Johnson Motors + BTS7960:**
   * *Change:* The original TB6612FNG driver (rated 1.2A) was replaced with **2× BTS7960 (43A) modules** to safely drive the high-current **12V 1000 RPM Johnson geared motors** (stall current 4A–7A each).
   * *Phase 5 Floor Torque Discovery:* Initial 25%–43% PWM (`54–110`) only spun wheels in mid-air due to 1000 RPM gearbox & tyre stiction; unlocked `MAX_PWM = 255` with a `140 ms` startup burst (`230` PWM) and live `+ / -` adjustment.
2. **Single-Board Chassis Architecture:**
   * *Change:* Built on a single $26.0\text{ cm} \times 20.0\text{ cm}$ ($5\text{ mm}$–$6\text{ mm}$ thick) MDF plate.
   * Motors mounted underneath via 37mm circular clamp brackets; electronics mounted on top with 2× 6mm wire pass-through holes.
   * Wheelbase $L = 190\text{ mm}$, Track Width $W = 235\text{ mm}$, giving an optimal aspect ratio $L/W = 0.81$ ($< 1.0$) for smooth skid-steering without tyre scrub.
3. **Sensor Array & Custom 3D-Printed Mounts (`cad/`):**
   * *Front & Rear Ultrasonics:* Mounted on 2× SG90 micro-servos using [`HC_SR04_Slim_Servo_Mount.stl`](../cad/stl/HC_SR04_Slim_Servo_Mount.stl) for active $\pm 45^\circ$ horizontal obstacle scanning.
   * *Left & Right Ultrasonics:* Fixed at 90° lateral using [`HC_SR04_L_Bracket.stl`](../cad/stl/HC_SR04_L_Bracket.stl) for corridor and single-wall tracking.
   * *4× Corner Cliff IRs (FL, FR, RL, RR):* Mounted at the extreme 4 corners facing **90° straight downward** (~20 mm above floor).
4. **MPU6050 (GY-521) Inertial Sensor:**
   * Mounted flat on high-density EVA foam tape at the chassis center of rotation.
   * Connected on shared I2C bus (`GPIO 21 SDA`, `GPIO 22 SCL`, `AD0 -> GND` for address `0x68`).
   * **Bench Test Result:** Silicon ID `0x68` verified, Accelerometer gravity reading $Z \approx -0.96\text{G}$, Gyro yaw rate drift $0.0\text{ deg/s}$, rotating left confirmed $+90^\circ$ Yaw sign (`GYRO_Z_SIGN = 1.0f`).
5. **Battery & Power System:**
   * 11.1V 3S **2600 mAh** Li-Po Battery strapped dead-center.
   * Direct XT60/T-plug connection (no toggle switch; plug in to power on, unplug to power off).
   * LM2596 Buck Converter calibrated with multimeter to **5.05V**.
   * Battery Voltage Monitor: $10\text{ k}\Omega$ top resistor + $1\text{ k}\Omega$ bottom resistor connected to ESP32 **GPIO 32** (Multiplier = $11.0\times$; ground leg currently pending recheck after reading `3.30V` rail saturation).
6. **User Input / E-Stop & Credential Separation:**
   * Uses the built-in **`BOOT` button on ESP32 (GPIO 0)**, eliminating an external push button.
   * Wi-Fi SSID and password isolated into gitignored `secrets.h` (with [`secrets.example.h`](../firmware/campus_rover_firmware/secrets.example.h) committed).

---

## 3. Verified Master ESP32 Pinout

| ESP32 Pin | Connected Component | Function / Signal | Voltage / Level | Status |
| :--- | :--- | :--- | :--- | :---: |
| **`VIN`** | LM2596 Buck `OUT+` | Master 5.05V Logic Power In | 5.05V DC | VERIFIED |
| **`GND`** | Common Ground Rail | System Reference Ground | 0V | VERIFIED |
| **`3V3`** | 4× IR Cliff Sensors + MPU6050 | 3.3V Sensor Power Rail | 3.3V DC | VERIFIED |
| **`GPIO 0`** | Built-in BOOT Button | User Button / E-Stop | 3.3V (Internal Pull-Up) | VERIFIED |
| **`GPIO 2`** | Left Sonar `TRIG` | Left ultrasonic trigger | 3.3V Trigger | VERIFIED |
| **`GPIO 4`** | Rear Sonar `TRIG` | Rear ultrasonic trigger | 3.3V Trigger | VERIFIED |
| **`GPIO 5`** | Front Sonar `TRIG` | Front ultrasonic trigger | 3.3V Trigger | VERIFIED |
| **`GPIO 12`**| Front Servo Signal | Front pan PWM (50 Hz) | 3.3V PWM (5.05V Power) | VERIFIED |
| **`GPIO 13`**| **FREE / EMPTY** | Reserved | — | SPARE |
| **`GPIO 14`**| **FREE / EMPTY** | Reserved | — | SPARE |
| **`GPIO 15`**| Right Sonar `TRIG` | Right ultrasonic trigger | 3.3V Trigger | VERIFIED |
| **`GPIO 16`**| Left Sonar `ECHO` | Left distance pulse | 3.3V (via 1k/2k divider) | VERIFIED |
| **`GPIO 17`**| Right Sonar `ECHO` | Right distance pulse | 3.3V (via 1k/2k divider) | VERIFIED |
| **`GPIO 18`**| Front Sonar `ECHO` | Front distance pulse | 3.3V (via 1k/2k divider) | VERIFIED |
| **`GPIO 19`**| Rear Sonar `ECHO` | Rear distance pulse | 3.3V (via 1k/2k divider) | VERIFIED |
| **`GPIO 21`**| MPU6050 `SDA` | I2C Data line | 3.3V Logic | VERIFIED |
| **`GPIO 22`**| MPU6050 `SCL` | I2C Clock line | 3.3V Logic | VERIFIED |
| **`GPIO 23`**| Rear Servo Signal | Rear pan PWM (50 Hz) | 3.3V PWM (5.05V Power) | VERIFIED |
| **`GPIO 25`**| Right Driver `RPWM` | Right Motors Forward PWM | 3.3V PWM | VERIFIED |
| **`GPIO 26`**| Left Driver `RPWM` | Left Motors Forward PWM | 3.3V PWM | VERIFIED |
| **`GPIO 27`**| Left Driver `LPWM` | Left Motors Reverse PWM | 3.3V PWM | VERIFIED (RECHECK REVERSE) |
| **`GPIO 32`**| Battery Monitor ADC | Battery voltage sense | 0.8V–1.15V (via 10k/1k) | RECHECK DIVIDER |
| **`GPIO 33`**| Right Driver `LPWM` | Right Motors Reverse PWM | 3.3V PWM | VERIFIED (RECHECK REVERSE) |
| **`GPIO 34`**| Front-Left IR `D0` | FL Cliff drop detect | 3.3V Digital Input | VERIFIED |
| **`GPIO 35`**| Front-Right IR `D0` | FR Cliff drop detect | 3.3V Digital Input | VERIFIED |
| **`GPIO 36`**| Rear-Left IR `D0` | RL Cliff drop detect | 3.3V Digital Input | VERIFIED |
| **`GPIO 39`**| Rear-Right IR `D0` | RR Cliff drop detect | 3.3V Digital Input | VERIFIED |

---

## 4. Software & Documentation Artifacts Saved in Repository

* **Firmware:**
  * [`firmware/campus_rover_firmware/campus_rover_firmware.ino`](../firmware/campus_rover_firmware/campus_rover_firmware.ino): Phase 5 Wi-Fi UDP, 100 Hz reflex & MPU6050 heading hold firmware.
  * [`firmware/campus_rover_firmware/secrets.example.h`](../firmware/campus_rover_firmware/secrets.example.h): Template for gitignored `secrets.h`.
* **Teleoperation:**
  * [`teleop/keyboard_teleop.py`](../teleop/keyboard_teleop.py): Python keyboard teleop script with live UDP telemetry HUD.
* **Diagnostics & Tests:**
  * [`tests/bench_test/bench_test.ino`](../tests/bench_test/bench_test.ino): Phase 4 sensor array smoke-test.
  * [`tests/radar_sweep/radar_sweep.ino`](../tests/radar_sweep/radar_sweep.ino): Dual-servo ultrasonic radar sweep test.
  * [`tests/mpu_test/mpu_test.ino`](../tests/mpu_test/mpu_test.ino): MPU6050 I2C health & live yaw test.
* **CAD & 3D Prints:**
  * [`cad/README.md`](../cad/README.md): Custom HC-SR04 L-bracket and servo mount STL/G-code files.
* **Phase Docs & Visualizers:**
  * [`docs/phase1_mechanical_blueprint.md`](phase1_mechanical_blueprint.md) through [`docs/phase7_mobile_web_ui.md`](phase7_mobile_web_ui.md)
  * [`docs/campus_rover_bom.md`](campus_rover_bom.md) & [`docs/pinout_and_wiring.md`](pinout_and_wiring.md)
  * [`docs/visualizers/phase1-mechanical-build.html`](visualizers/phase1-mechanical-build.html)
  * [`docs/visualizers/project_status_audit.html`](visualizers/project_status_audit.html)
  * [`docs/visualizers/phase-by-phase-roadmap.html`](visualizers/phase-by-phase-roadmap.html)
  * [`README.md`](../README.md): Master engineering guide.
