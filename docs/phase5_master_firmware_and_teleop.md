# Campus Rover v2.0 — Phase 5: ESP32 Master Reflex Firmware & Teleoperation

**Phase Status:** **CURRENT / IN PROGRESS**  
**Associated Code:** `firmware/campus_rover_firmware/campus_rover_firmware.ino`, `teleop/keyboard_teleop.py`.

---

## 1. Master Firmware Architecture

The ESP32 firmware operates as a dual-rate real-time system:
1. **100 Hz Local Hardware Reflex Loop ($10\text{ ms}$ interval):**
   * Checks the 4 cliff sensors in $< 5\text{ ms}$. If any wheel hangs over a drop, motors instantly hard-brake before the Wi-Fi stack is even notified.
   * Enforces front ultrasonic safety buffer ($18\text{ cm}$): Prevents running forward into walls even if commanded by the user.
   * Maintains $500\text{ ms}$ Watchdog Timer: Automatically halts all motors if UDP packets stop arriving.
   * Runs MPU6050 gyro integration and heading hold PID loop.
2. **20 Hz UDP Telemetry & Network Server ($50\text{ ms}$ interval):**
   * Listens on UDP port `8888` for single-character movement commands (`F`, `B`, `L`, `R`, `S`).
   * Broadcasts real-time JSON telemetry packets to the connected laptop.

---

## 2. Closed-Loop Gyro Heading Hold (Straight Driving)

Because 4 individual DC motors have slight manufacturing variances in RPM, driving open-loop causes the rover to veer left or right.

With the verified MPU6050:
1. When `'F'` (Forward) is initiated, the current yaw angle is latched as `targetYaw`.
2. Every $10\text{ ms}$, the current gyro yaw rate ($\Delta\theta$) is integrated into `currentYaw`.
3. An error is calculated:
   $$\text{error} = \text{targetYaw} - \text{currentYaw}$$
4. A proportional trim ($\Delta PWM = K_p \times \text{error}$) is applied:
   $$\text{PWM}_{\text{left}} = \text{BASE\_PWM} - \Delta PWM$$
   $$\text{PWM}_{\text{right}} = \text{BASE\_PWM} + \Delta PWM$$
5. Result: The rover tracks a straight corridor trajectory without colliding with walls.

---

## 3. Precision $90^\circ$ and $180^\circ$ Closed-Loop Turning

Instead of guessing turn duration based on a timer, turning commands use the MPU6050:
* `'L'` (Turn Left): latches $\text{targetYaw} = \text{currentYaw} + 90.0^\circ$. Spins until gyro reads within $\pm 1.5^\circ$ of target, then executes active brake.
* `'R'` (Turn Right): latches $\text{targetYaw} = \text{currentYaw} - 90.0^\circ$. Spins until gyro reads within $\pm 1.5^\circ$ of target.

---

## 4. Laptop Teleoperation (`teleop/keyboard_teleop.py`)

Controls the rover from any Windows/macOS/Linux terminal:
* **`W`**: Drive Forward (with collision guard)
* **`S`**: Drive Backward
* **`A`**: Pivot Left
* **`D`**: Pivot Right
* **`SPACE`**: Full Emergency Stop
* **Live HUD:** Shows battery voltage, battery percentage bar, 4-way ultrasonic distances, cliff sensor alerts, and current heading.
