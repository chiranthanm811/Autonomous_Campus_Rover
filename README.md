# Campus Rover v2.0

An autonomous 4WD ESP32-based floor-navigation campus rover engineered on an MDF chassis ($260\text{ mm} \times 200\text{ mm}$). Built to navigate closed corridors, single-wall open lobbies, and multi-branch classroom wings via wireless telemetry and offboard Python map graph planning.

---

## 1. Project Phase Roadmap

| Phase | Milestone | Documentation | Status |
| :---: | :--- | :--- | :---: |
| **Phase 1** | **Mechanical Chassis Build** | [`docs/phase1_mechanical_blueprint.md`](docs/phase1_mechanical_blueprint.md) | **COMPLETE** |
| **Phase 2** | **Power Regulation & Dividers** | [`docs/phase2_power_and_regulation.md`](docs/phase2_power_and_regulation.md) | **COMPLETE** |
| **Phase 3** | **Signal Wiring & Master Pinout** | [`docs/phase3_signal_wiring.md`](docs/phase3_signal_wiring.md) | **COMPLETE** |
| **Phase 4** | **Subsystem Bench Smoke Tests** | [`docs/phase4_bench_smoke_tests.md`](docs/phase4_bench_smoke_tests.md) | **COMPLETE** |
| **Phase 5** | **ESP32 Master Reflex Firmware** | [`docs/phase5_master_firmware_and_teleop.md`](docs/phase5_master_firmware_and_teleop.md) | **IN PROGRESS** |
| **Phase 6** | **Python Map Builder & A\* Graph** | [`docs/phase6_map_builder_architecture.md`](docs/phase6_map_builder_architecture.md) | QUEUED |
| **Phase 7** | **Mobile Web UI & Dispatcher** | [`docs/phase7_mobile_web_ui.md`](docs/phase7_mobile_web_ui.md) | QUEUED |

> **Current Progress (Phase 5):** Wi-Fi UDP telemetry, MPU6050 gyro calibration, ultrasonic safety stop (`30 cm`), cliff bypass toggle, elevated 4-wheel spin polarity check, and forward floor drive are verified. Next up: reverse/turn PWM boost, straight-line gyro tuning, and `GPIO 32` battery divider verification.

---

## 2. Repository Structure

```text
Campus_Rover/
├── cad/
│   ├── stl/                                  # 3D printable ultrasonic & servo mounts (.stl)
│   ├── gcode/                                # Sliced toolpaths for Julia 250 printer (.gcode)
│   └── README.md
├── docs/
│   ├── phase1_mechanical_blueprint.md        # Phase 1: 2D drilling coords & motor brackets
│   ├── phase2_power_and_regulation.md        # Phase 2: LM2596 buck, divider math & common GND
│   ├── phase3_signal_wiring.md               # Phase 3: Master ESP32 pinout & BTS7960 wiring
│   ├── phase4_bench_smoke_tests.md           # Phase 4: Diagnostic logs & MPU6050 verification
│   ├── phase5_master_firmware_and_teleop.md  # Phase 5: Reflex loop architecture & UDP teleop
│   ├── phase6_map_builder_architecture.md    # Phase 6: Option A junction bookmarks & A* graph
│   ├── phase7_mobile_web_ui.md               # Phase 7: Mobile web UI & QR code dispatching
│   ├── campus_rover_bom.md                   # Verified Bill of Materials
│   ├── pinout_and_wiring.md                  # Master wiring reference
│   ├── project_history_and_status.md         # Full chronological engineering audit log
│   └── visualizers/
│       ├── phase1-mechanical-build.html      # Interactive chassis visualizer
│       ├── phase-by-phase-roadmap.html       # Interactive 7-phase status roadmap
│       └── project_status_audit.html         # Interactive project status audit
├── firmware/
│   └── campus_rover_firmware/
│       ├── campus_rover_firmware.ino         # Master ESP32 reflex, gyro & UDP firmware
│       └── secrets.example.h                 # Wi-Fi credentials template (copy to secrets.h)
├── teleop/
│   └── keyboard_teleop.py                    # Python WASD teleoperation controller + live HUD
├── tests/
│   ├── bench_test/
│   │   └── bench_test.ino                    # All-in-one sensor array diagnostic
│   ├── mpu_test/
│   │   └── mpu_test.ino                      # MPU6050 I2C health & motion test
│   └── radar_sweep/
│       └── radar_sweep.ino                   # Dual-servo ultrasonic radar sweep test
├── .gitignore                                # Excludes secrets.h, build artifacts & caches
├── README.md                                 # Master repository guide
└── requirements.txt                          # Python dependencies
```

---

## 3. Hardware Specifications

* **Microcontroller:** ESP32 DevKit V1 (240 MHz Dual-Core Tensilica LX6)
* **Chassis:** Single MDF Deck ($260\text{ mm} \times 200\text{ mm}$, $5\text{–}6\text{ mm}$ thick)
* **Motors:** 4× 12V 1000 RPM Johnson DC Geared Motors
* **Drivers:** 2× BTS7960 (43A continuous H-Bridge modules)
* **Wheels:** 4× $70\text{ mm} \text{ diameter} \times 40\text{ mm} \text{ width}$ rubber tyres (with $6\text{ mm}$ shaft couplings)
* **Power Source:** 11.1V 3S 2600 mAh Li-Po Battery via direct XT60 connector
* **Voltage Regulation:** LM2596 DC-DC Buck Converter tuned to $5.05\text{V}$
* **Inertial Sensing:** MPU6050 6-DOF IMU (I2C address `0x68`) on anti-vibration EVA foam
* **Obstacle Sensing:** 4× HC-SR04 Ultrasonic rangefinders with $1\text{k}\Omega / 2\text{k}\Omega$ echo dividers (`cad/` brackets)
* **Radar Panning:** 2× SG90 Micro Servos ($\pm 45^\circ$ Front & Rear active scanning mounts)
* **Cliff Protection:** 4× Downward IR Sensors ($90^\circ$ at all 4 corners)
* **Battery Monitor:** $10\text{k}\Omega / 1\text{k}\Omega$ voltage divider connected to GPIO 32 ($11.0\times$ multiplier)

---

## 4. Quickstart Guide

### Step 1: Configure Wi-Fi Credentials
Copy [`firmware/campus_rover_firmware/secrets.example.h`](firmware/campus_rover_firmware/secrets.example.h) to `firmware/campus_rover_firmware/secrets.h` (gitignored) and enter your Wi-Fi `SSID` and password.

### Step 2: Upload Master Firmware
1. Open [`firmware/campus_rover_firmware/campus_rover_firmware.ino`](firmware/campus_rover_firmware/campus_rover_firmware.ino) in Arduino IDE.
2. Select Board: **"ESP32 Dev Module"**.
3. Upload to your ESP32 while holding the rover still (~2s during boot for gyro calibration).
4. Open Serial Monitor at **115200 baud** and record the assigned IP address (e.g., `192.168.1.XX`).

### Step 3: Install Python Dependencies & Run Teleoperation
```bash
pip install -r requirements.txt
python teleop/keyboard_teleop.py <ROVER_IP>
```
* **`W / A / S / D`**: Drive forward / spin left / reverse / spin right
* **`SPACE`**: Emergency stop
* **`+ / -`**: Adjust motor PWM power live
* **`T / H / C`**: Zero yaw heading / toggle gyro heading hold / toggle cliff safety guard
