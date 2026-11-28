# Campus Rover v2.0 — Phase 7: Mobile Web UI & Dispatcher

**Phase Status:** **QUEUED / PENDING**  
**Associated Target Modules:** `web_app/app.py`, `web_app/templates/index.html`, `web_app/static/qr_codes/`.

---

## 1. Overview & User Experience

Phase 7 provides a zero-install mobile web application served by the laptop (`http://<laptop-ip>:5000`):
* Any student, staff member, or professor connected to the local Wi-Fi can open the web page on their smartphone.
* Users select their destination classroom from a dropdown, place their item onto the rover, and click **"Dispatch Rover"**.

---

## 2. Key Features

### A. Mobile-Responsive Dispatch Dashboard
* **Classroom Selector:** Dynamically populated from `floor_map.json`.
* **Live Mission Status:** Shows current waypoint, estimated time of arrival (ETA), and active navigation mode (Corridor / Lobby / Turn).
* **Live Telemetry Gauge:** Real-time battery percentage indicator, distance to destination, and obstacle alerts.
* **Emergency Halt Button:** A large red web E-Stop button that immediately broadcasts UDP command `'S'` to halt the rover.

### B. Classroom QR Code Dispatching
* Each classroom has a printable QR code posted near the door:
  * Scanning the QR code opens `http://<laptop-ip>:5000/room/101`.
  * The web interface automatically selects that classroom as the destination or offers a one-tap **"Return Rover to Base"** button.

### C. Audio Voice Alerts (HTML5 Web Speech API)
* When arriving at a destination classroom, the rover's web dispatcher triggers an audible announcement via the phone's browser or connected speaker:
  *"Campus Rover has arrived with delivery for Classroom 101. Please collect your parcel."*
