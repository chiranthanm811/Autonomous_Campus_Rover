"""
Campus Rover v2.0 — Laptop Keyboard Teleoperation Controller
Communicates with ESP32 Rover over Wi-Fi UDP at 20 Hz

Keyboard -> Rover UDP Command Mapping:
  W     -> 'F' (Forward)
  S     -> 'B' (Backward)
  A     -> 'L' (Spin Left)
  D     -> 'R' (Spin Right)
  SPACE -> 'S' (Stop / Brake)
  T     -> 'T' (Tare Yaw Heading to 0.0 deg)
  H     -> 'H' (Toggle Gyro Heading Hold ON/OFF)
  C     -> 'C' (Toggle Cliff Safety Guard ON/OFF)
  + / = -> '+' (Increase Motor Speed PWM +10)
  -     -> '-' (Decrease Motor Speed PWM -10)
  Q     -> 'S' (Stop and Quit)
"""

import json
import msvcrt
import socket
import sys
import time

ROVER_PORT = 8888

KEY_TO_UDP = {
    "W": "F",
    "S": "B",
    "A": "L",
    "D": "R",
    " ": "S",
}

CMD_LABELS = {
    "F": "FWD  ",
    "B": "BACK ",
    "L": "LEFT ",
    "R": "RIGHT",
    "S": "STOP ",
}


def main():
    print("=" * 78)
    print("         CAMPUS ROVER v2.0 — WIRELESS TELEOP CONTROLLER")
    print("=" * 78)

    if len(sys.argv) > 1:
        rover_ip = sys.argv[1]
    else:
        rover_ip = input("Enter Rover IP Address (from Serial Monitor): ").strip()
        if not rover_ip:
            rover_ip = "192.168.1.100"

    print(f"\nConnecting to Rover at {rover_ip}:{ROVER_PORT}...")
    print("-" * 78)
    print(" CONTROLS:")
    print("   [W] = Forward   [S] = Backward   [A] = Spin Left   [D] = Spin Right")
    print("   [SPACE] = Stop  [+] = Faster     [-] = Slower      [T] = Zero Yaw")
    print("   [H] = Heading Hold ON/OFF   [C] = Cliff Guard ON/OFF   [Q] = Quit")
    print("-" * 78)

    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.setblocking(False)

    active_cmd = "S"
    last_telem = None

    try:
        while True:
            # Handle all buffered keypresses cleanly
            while msvcrt.kbhit():
                raw_ch = msvcrt.getch()
                if raw_ch in (b"\x00", b"\xe0"):
                    if msvcrt.kbhit():
                        msvcrt.getch()
                    continue

                key = raw_ch.decode("utf-8", errors="ignore").upper()
                if key in KEY_TO_UDP:
                    active_cmd = KEY_TO_UDP[key]
                elif key in ("+", "="):
                    sock.sendto(b"+", (rover_ip, ROVER_PORT))
                elif key == "-":
                    sock.sendto(b"-", (rover_ip, ROVER_PORT))
                elif key == "T":
                    sock.sendto(b"T", (rover_ip, ROVER_PORT))
                elif key == "H":
                    sock.sendto(b"H", (rover_ip, ROVER_PORT))
                elif key == "C":
                    sock.sendto(b"C", (rover_ip, ROVER_PORT))
                elif key == "Q":
                    sock.sendto(b"S", (rover_ip, ROVER_PORT))
                    print("\nEmergency Stop sent. Shutting down controller...")
                    return

            # Send continuous keepalive / active drive command at 20 Hz
            sock.sendto(active_cmd.encode(), (rover_ip, ROVER_PORT))

            # Drain all queued telemetry packets and keep the newest reading
            while True:
                try:
                    data, _ = sock.recvfrom(512)
                    last_telem = json.loads(data.decode("utf-8"))
                except BlockingIOError:
                    break
                except (json.JSONDecodeError, UnicodeDecodeError):
                    continue

            if last_telem:
                if not last_telem.get("ce", 1):
                    cliff_str = "BYPASS "
                elif last_telem.get("cliff"):
                    cliff_str = "!CLIFF!"
                else:
                    cliff_str = "OK     "
                batt_str = f"{last_telem.get('v', 0.0):4.1f}V ({last_telem.get('pct', 0):3.0f}%)"
                hh_str = "ON " if last_telem.get("hh", 1) else "OFF"
                yaw_val = last_telem.get("yaw", 0.0)
                pwm_val = last_telem.get("pwm", 110)
                cmd_label = CMD_LABELS.get(active_cmd, active_cmd)

                print(
                    f"\r[BATT:{batt_str}] "
                    f"[YAW:{yaw_val:+6.1f}deg HH:{hh_str}] "
                    f"[PWM:{pwm_val:3d}] "
                    f"[F:{last_telem.get('f', 0):3.0f} B:{last_telem.get('b', 0):3.0f} "
                    f"L:{last_telem.get('l', 0):3.0f} R:{last_telem.get('r', 0):3.0f}cm] "
                    f"[CLIFF:{cliff_str}] [CMD:{cmd_label}]  ",
                    end="",
                    flush=True,
                )

            time.sleep(0.05)  # 20 Hz loop

    except KeyboardInterrupt:
        sock.sendto(b"S", (rover_ip, ROVER_PORT))
        print("\nEmergency Stop sent. Exited cleanly.")
    finally:
        sock.close()


if __name__ == "__main__":
    main()
