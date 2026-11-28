# Campus Rover v2.0 — Phase 6: Python Map Builder & A* Graph Engine

**Phase Status:** **QUEUED / PENDING**  
**Associated Target Modules:** `mapping/map_builder.py`, `mapping/path_planner.py`, `mapping/floor_map.json`.

---

## 1. Overview & Strategy

Phase 6 implements the navigation intelligence on the laptop, allowing the rover to navigate complex campus environments without needing expensive $300 LiDAR sensors or high-end Jetson computers.

### Navigation Modes Covered:
1. **Closed Corridors:** Dual-wall ultrasonic centering + MPU6050 heading lock.
2. **Single-Wall Open Lobbies:** Single-wall following using lateral sonars (holding fixed $40\text{ cm}$ offset from the active wall).
3. **Multi-Branch Junctions:** Option A Junction Bookmarks & Return Branching.

---

## 2. Option A: Junction Bookmarks Architecture

When driving the rover during the initial mapping run:
* **Hallway Straightaways:** The user drives forward with `W`. The script records elapsed time, estimated distance (wheel speed $\times$ time), and MPU6050 heading angle.
* **Junctions & Branches:** When reaching a corridor split (T-junction, 4-way intersection), the user presses `J` in the terminal to drop a **Junction Bookmark** (`J1`, `J2`, etc.).
* **Classrooms / Destinations:** When in front of a delivery stop, the user presses `C` to name and tag the room (`Classroom 101`, `Lab B`, `Staff Room`).
* **Branch Return Logic:** When an autonomous delivery finishes at a classroom down a dead-end branch, the rover performs a precise $180^\circ$ gyro turnaround, drives straight back to the saved junction bookmark (`J1`), and turns into the main trunk.

---

## 3. Floor Map Graph Schema (`floor_map.json`)

The floor map is stored as a lightweight directed graph:

```json
{
  "nodes": {
    "HOME": {"type": "dock", "x": 0.0, "y": 0.0},
    "J1": {"type": "junction", "x": 15.0, "y": 0.0, "branches": ["HALL_A", "HALL_B"]},
    "ROOM_101": {"type": "classroom", "x": 15.0, "y": 12.0, "name": "Physics Lab"},
    "ROOM_102": {"type": "classroom", "x": 30.0, "y": 0.0, "name": "Dean Office"}
  },
  "edges": [
    {"from": "HOME", "to": "J1", "distance_m": 15.0, "heading_deg": 0.0, "nav_mode": "corridor"},
    {"from": "J1", "to": "ROOM_101", "distance_m": 12.0, "heading_deg": 90.0, "nav_mode": "single_wall"},
    {"from": "J1", "to": "ROOM_102", "distance_m": 15.0, "heading_deg": 0.0, "nav_mode": "corridor"}
  ]
}
```

---

## 4. A* Shortest-Path Graph Solver

When a delivery order is received (e.g. `HOME -> ROOM_101`):
1. The A* algorithm computes the optimal sequence of nodes: `["HOME", "J1", "ROOM_101"]`.
2. It breaks the journey into sequential movement primitives:
   * Segment 1: Drive forward $15.0\text{ m}$ at heading $0^\circ$ with corridor wall centering.
   * Node `J1`: Execute precision $90.0^\circ$ left gyro turn.
   * Segment 2: Drive forward $12.0\text{ m}$ at heading $90^\circ$ tracking the left lobby wall.
   * Stop at `ROOM_101` and alert the recipient.
