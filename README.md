# Autonomous Campus Rover (v2.0)

**A low-cost 4WD ESP32 indoor delivery robot built to navigate campus corridors, open single-wall lobbies, and multi-branch classroom wings without LiDAR or onboard companion computers.**

## Overview

Traditional indoor mobile robots rely on expensive rotating LiDAR scanners and power-hungry single-board computers (like Jetson or Raspberry Pi). **Autonomous Campus Rover** replaces that hardware overhead with a lightweight **dual-layer architecture**:

- **Real-Time ESP32 Controller (`100 Hz` safety loop):** Runs onboard the rover (`ESP32 DevKit V1`), driving four `12V 1000 RPM` Johnson geared motors through dual `BTS7960` (`43A`) H-bridge drivers while reading four `HC-SR04` ultrasonic sensors (`2×` on `SG90` panning servos), four downward corner IR cliff sensors, battery voltage (`GPIO 32`), and an `MPU6050` 6-DOF IMU for closed-loop straight-line heading stabilization.
- **Offboard Python Control & Planning (`20 Hz` Wi-Fi UDP):** Handles wireless keyboard teleoperation and live sensor telemetry (`teleop/keyboard_teleop.py`) today, expanding in Phases 6–7 into floor-graph mapping, A\* classroom routing, and smartphone web/QR dispatching.

---

## 1. System Architecture & Key Features

The rover follows a **Split-Brain Robotics Architecture**:

* **Onboard Hardware Reflex Loop (ESP32 DevKit V1 @ ~50–100 Hz):**
  * **Instant Safety Reflexes:** Four downward-facing corner IR sensors halt all wheels in `< 5 ms` at stairs or floor drop-offs (with a live teleop toggle for bench lifting tests), alongside an onboard `BOOT` (`GPIO 0`) emergency stop.
  * **360° Ultrasonic Obstacle Shield:** Staggered `15 ms` pinging prevents cross-talk across Front, Rear, Left, and Right `HC-SR04` sensors (level-shifted $5\text{V} \rightarrow 3.3\text{V}$ via $1\text{k}\Omega / 2\text{k}\Omega$ dividers), enforcing an automatic `30 cm` forward/rear collision stop.
  * **Closed-Loop Inertial Stabilization:** `MPU6050` 6-DOF gyro integration tracks live chassis heading (`yaw`) to compensate left/right motor speed mismatch during straight driving.
  * **High-Power Drivetrain Control:** Dual `BTS7960` (`43A`) H-bridge drivers push four `12V 1000 RPM` Johnson geared motors with a startup kick-start pulse (`140 ms @ 230 PWM`) to break floor tyre stiction cleanly.
  * **Failsafe Watchdog:** Automatically brakes all motors if Wi-Fi UDP packets drop for more than `500 ms`.

* **Offboard Compute & Control (Python PC / Laptop @ 20 Hz):**
  * **Wireless Teleoperation & Live HUD:** Real-time UDP keyboard driver (`teleop/keyboard_teleop.py`) displaying battery voltage, heading angle, heading-hold status, PWM throttle, 4-direction distances, and cliff alerts.
  * **Planned Autonomous Stack (Phases 6–7):** Interactive `floor_map.json` graph builder with junction bookmarks (`Option A`), A\* shortest-path planner, corridor centering / single-wall lobby following, and a mobile Flask web dispatcher with classroom QR codes.

---

## 2. Project Phase Roadmap

| Phase | Milestone | Documentation | Implementation Status |
| :---: | :--- | :--- | :---: |
| **Phase 1** | **Mechanical Chassis Build** | [`docs/phase1_mechanical_blueprint.md`](docs/phase1_mechanical_blueprint.md) | **COMPLETE** (Built & mounted) |
| **Phase 2** | **Power Regulation & Dividers** | [`docs/phase2_power_and_regulation.md`](docs/phase2_power_and_regulation.md) | **COMPLETE** (`5.05V` buck & dividers wired) |
| **Phase 3** | **Signal Wiring & Master Pinout** | [`docs/phase3_signal_wiring.md`](docs/phase3_signal_wiring.md) | **COMPLETE** (All subsystems wired) |
| **Phase 4** | **Subsystem Bench Smoke Tests** | [`docs/phase4_bench_smoke_tests.md`](docs/phase4_bench_smoke_tests.md) | **COMPLETE** (Sensors & IMU verified live) |
| **Phase 5** | **ESP32 Master Reflex Firmware** | [`docs/phase5_master_firmware_and_teleop.md`](docs/phase5_master_firmware_and_teleop.md) | **IN PROGRESS** (Forward drive verified; tuning reverse/turns/gyro) |
| **Phase 6** | **Python Map Builder & A\* Graph** | [`docs/phase6_map_builder_architecture.md`](docs/phase6_map_builder_architecture.md) | **QUEUED** (Architecture documented) |
| **Phase 7** | **Mobile Web UI & Dispatcher** | [`docs/phase7_mobile_web_ui.md`](docs/phase7_mobile_web_ui.md) | **QUEUED** (Design spec documented) |

---

## 3. Repository Structure

```text
Autonomous_Campus_Rover/
├── cad/
│   ├── stl/                                  # 3D printable ultrasonic & servo mounts (.stl)
│   ├── gcode/                                # Sliced printer toolpaths (.gcode)
│   └── README.md
├── docs/
│   ├── phase1_mechanical_blueprint.md        # Phase 1: Chassis geometry & drilling guide
│   ├── phase2_power_and_regulation.md        # Phase 2: Buck regulation & divider calculations
│   ├── phase3_signal_wiring.md               # Phase 3: Master ESP32 pinout & BTS7960 wiring
│   ├── phase4_bench_smoke_tests.md           # Phase 4: Bench sensor & MPU6050 serial logs
│   ├── phase5_master_firmware_and_teleop.md  # Phase 5: Reflex loop, heading hold & UDP teleop
│   ├── phase6_map_builder_architecture.md    # Phase 6: Junction bookmarks & A* navigation design
│   ├── phase7_mobile_web_ui.md               # Phase 7: Flask web dispatcher & QR workflow
│   ├── campus_rover_bom.md                   # Complete verified Bill of Materials
│   ├── pinout_and_wiring.md                  # Electrical rails & conflict-free GPIO reference
│   ├── project_history_and_status.md         # Engineering decision & verification log
│   └── visualizers/
│       ├── phase1-mechanical-build.html      # Interactive chassis build visualizer
│       ├── phase-by-phase-roadmap.html       # Interactive 7-phase progress roadmap
│       └── project_status_audit.html         # Interactive hardware/software status audit
├── firmware/
│   └── campus_rover_firmware/
│       ├── campus_rover_firmware.ino         # Main ESP32 reflex, gyro & UDP server firmware
│       └── secrets.example.h                 # Wi-Fi credential template (copy to secrets.h)
├── teleop/
│   └── keyboard_teleop.py                    # Python WASD teleoperation & live telemetry HUD
├── tests/
│   ├── bench_test/bench_test.ino             # Ultrasonic, cliff IR, servo & ADC bench test
│   ├── mpu_test/mpu_test.ino                 # Standalone MPU6050 I2C & yaw calibration check
│   └── radar_sweep/radar_sweep.ino           # Dual-servo ultrasonic radar sweep check
├── .gitignore                                # Excludes secrets.h, build files & Python cache
├── README.md                                 # Project overview & quickstart guide
└── requirements.txt                          # Python package dependencies
```

---

## 4. Hardware Specifications

| Subsystem | Hardware Choice | Key Engineering Notes |
| :--- | :--- | :--- |
| **Compute** | ESP32 DevKit V1 (240 MHz Dual-Core) | Hardware Wi-Fi UDP server + onboard `GPIO 0` E-stop |
| **Chassis** | Single-Board MDF ($260 \times 200 \times 5\text{–}6\text{ mm}$) | Wheelbase $190\text{ mm}$, track width $235\text{ mm}$ ($L/W = 0.81$) |
| **Motors & Drivers** | 4× 12V 1000 RPM Johnson Geared + 2× BTS7960 (`43A`) | 37mm clamp brackets, 6mm couplings, $70 \times 40\text{ mm}$ rubber tyres |
| **Power & Regulation** | 11.1V 3S 2600 mAh Li-Po + LM2596 Buck (`5.05V`) | Direct XT60 harness + $10\text{k}\Omega / 1\text{k}\Omega$ ADC divider (`GPIO 32`) |
| **Obstacle Array** | 4× HC-SR04 Sonars + 2× SG90 Panning Servos | Front/Rear servo mounts (`cad/`); $1\text{k}\Omega / 2\text{k}\Omega$ echo dividers |
| **IMU & Cliff Safety** | MPU6050 (`I2C 0x68`) + 4× Corner IR Sensors | IMU on EVA anti-vibration foam; IRs mounted $90^\circ$ straight down |

Full wiring and pin tables are maintained in [`docs/pinout_and_wiring.md`](docs/pinout_and_wiring.md) and [`docs/campus_rover_bom.md`](docs/campus_rover_bom.md).

---

## 5. Quickstart Guide

### 1. Clone & Install Python Dependencies
```bash
git clone https://github.com/chiranthanm811/Autonomous_Campus_Rover.git
cd Autonomous_Campus_Rover
pip install -r requirements.txt
```

### 2. Configure Wi-Fi Credentials
Copy [`firmware/campus_rover_firmware/secrets.example.h`](firmware/campus_rover_firmware/secrets.example.h) to `firmware/campus_rover_firmware/secrets.h` (gitignored) and fill in your Wi-Fi `SSID` and password.

### 3. Flash ESP32 Firmware
1. Open [`firmware/campus_rover_firmware/campus_rover_firmware.ino`](firmware/campus_rover_firmware/campus_rover_firmware.ino) in Arduino IDE (`ESP32 Dev Module`).
2. Upload while keeping the rover stationary (~2 seconds at boot for MPU6050 gyro bias calibration).
3. Open Serial Monitor at **`115200` baud** and note the printed IP address (`ROVER IP ADDRESS`).

### 4. Run Wireless Teleoperation (Windows)
```bash
python teleop/keyboard_teleop.py <ROVER_IP>
```

| Key | Action |
| :---: | :--- |
| **`W` / `S`** | Drive Forward / Reverse (with `30 cm` collision buffer) |
| **`A` / `D`** | Spin Left / Right |
| **`SPACE`** | Instant Brake / Stop (`'S'`) |
| **`+` / `-`** | Increase / decrease motor PWM speed live (`60`–`255`) |
| **`T`** | Tare / Zero gyro yaw angle (`0.0°`) |
| **`H`** | Toggle closed-loop gyro heading hold (`ON`/`OFF`) |
| **`C`** | Toggle cliff IR emergency stop guard (`ON`/`BYPASS`) |
| **`Q`** | Send Emergency Stop & quit |
