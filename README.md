# Smart Cooler — ESP32 IoT Air Cooler Controller

> Control your custom air cooler from any browser on your local network.

---

## Product Photo

https://github.com/user-attachments/assets/b6d34468-cbd0-49bc-9e1c-14113d08942b

---

<img width="431" height="448" alt="image" src="https://github.com/user-attachments/assets/a65c45a4-aad0-4ea2-b65e-f8e4ef31a911" />


---

## What It Does

A WiFi-connected ESP32 serves a mobile-friendly web dashboard that lets you toggle three components of a custom air cooler independently:

| Component | What it controls |
|-----------|-----------------|
| **Fan** | Main airflow blower |
| **Pump** | Water circulation pump (wet cooling) |
| **Swing** | Oscillating louver motor |

Open the ESP32's IP address in any browser on the same WiFi — you get three toggle switches with live state sync. No app required.

---

## Hardware

| Part | Details |
|------|---------|
| Microcontroller | ESP32 development board |
| Relay module | **4-channel, active-low** (LOW = relay closed = device ON) |
| Controlled load | 220V AC devices switched through relay contacts |

---

## Wiring — ESP32 to 4-Channel Relay Module

```mermaid
graph LR
    subgraph ESP32["ESP32 Dev Board"]
        G26["GPIO 26"]
        G25["GPIO 25"]
        G27["GPIO 27"]
        G33["GPIO 33"]
        GND_ESP["GND"]
        V3["3.3V / 5V"]
    end

    subgraph RELAY["4-Channel Relay Module"]
        IN1["IN1"]
        IN2["IN2"]
        IN3["IN3"]
        IN4["IN4"]
        GND_REL["GND"]
        VCC["VCC"]
    end

    subgraph DEVICES["Controlled Devices (220V AC)"]
        PUMP["💧 Water Pump"]
        FAN["💨 Fan"]
        SPARE["— Spare (unused)"]
        SWING["🌀 Swing Motor"]
    end

    G26  -->|"signal"| IN1
    G25  -->|"signal"| IN2
    G33  -->|"signal"| IN3
    G27  -->|"signal"| IN4
    GND_ESP --> GND_REL
    V3      --> VCC

    IN1 -->|"relay contact"| PUMP
    IN2 -->|"relay contact"| FAN
    IN3 -->|"relay contact"| SPARE
    IN4 -->|"relay contact"| SWING
```

**Active-low logic:** all pins initialise `HIGH` at boot (relays open, devices OFF). Writing `LOW` closes the relay and switches the device ON.

---

## How to Flash

1. Install the **ESP32 board package** in Arduino IDE.
2. Open `smart_cooler_web_server.ino`.
3. Edit the WiFi credentials at the top of the file if needed.
4. Select your ESP32 board and COM port, then upload.
5. Open Serial Monitor at **115200 baud** — the IP address is printed once connected.
6. Navigate to that IP in a browser.

---

## Web Interface

The ESP32 hosts a single-page app embedded directly in the firmware (no SD card or SPIFFS needed).

**Dark green glassmorphism UI** — works on phone and desktop.

```
┌─────────────────────────────┐
│       * Smart Cooler        │
│   Unique Air Cooler · ESP32 │
│                             │
│  [FAN ] Fan          ●──○  │
│  [SWG ] Swing        ●──○  │
│  [PMP ] Pump         ●──○  │
│                             │
│         Connected           │
└─────────────────────────────┘
```

### REST API

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/` | GET | Serves the HTML dashboard |
| `/state` | GET | Returns `{"fan":false,"swing":false,"pump":false}` |
| `/control?name=fan&val=1` | GET | Turns fan ON (`val=0` turns it OFF) |
| `/control?name=pump&val=1` | GET | Turns pump ON |
| `/control?name=swing&val=1` | GET | Turns swing ON |

---

## WiFi Fallback

The firmware tries two SSIDs automatically. If the first fails it falls back to the second. If both fail the ESP32 restarts and tries again.

Edit these four lines in `smart_cooler_web_server.ino` to match your network:

```cpp
const char* ssid1     = "YourNetwork";
const char* password1 = "YourPassword";
const char* ssid2     = "YourBackupNetwork";
const char* password2 = "YourBackupPassword";
```

---

## How We Built It — Step by Step

The project was developed in four incremental testing phases before the final web server sketch. Each phase validated one layer before adding the next.

---

### Phase 1 — Relay Module Verification
**File:** `Testing Phase/01 simple_relay_test.ino`

**Goal:** Confirm the 4-channel relay module is wired correctly and responds to the ESP32 GPIO signals.

The sketch fires each relay channel one at a time for 1 second with a 500 ms gap, printing to Serial. This proved:
- All four GPIO pins (26, 25, 33, 27) correctly map to IN1–IN4
- The module is **active-low** — `LOW` energises the coil, `HIGH` releases it
- All relays click audibly and the LEDs on the board light up

```
Relay 1 ON  → 1 s → Relay 1 OFF
Relay 2 ON  → 1 s → Relay 2 OFF
Relay 3 ON  → 1 s → Relay 3 OFF
Relay 4 ON  → 1 s → Relay 4 OFF
```

---

### Phase 2 — Pump Alone
**File:** `Testing Phase/02 pump.ino`

**Goal:** Verify the pump turns on and off reliably without anything else running.

10-second startup delay (to allow everything to settle), then the pump cycles ON/OFF every 10 seconds in `loop()`. Confirmed no inrush current issues and the relay holds reliably under load.

```
[boot]  → wait 10 s
→ PUMP ON  (10 s)
→ PUMP OFF (10 s)
→ repeat
```

---

### Phase 3 — Pump + Fan Sequence
**File:** `Testing Phase/03 pump_Fan.ino`

**Goal:** Test a two-device handoff — pump primes the water pad, then the fan blows through it.

Runs once in `setup()` (no loop). The sequence mirrors how a real evaporative cooler works: wet the pad first, then push air through it.

```
wait 30 s total (20 + 10)
→ PUMP ON  (10 s)  — wet the cooling pad
→ PUMP OFF
→ FAN ON   (15 s)  — blow cool air
→ FAN OFF
→ done
```

---

### Phase 4 — Full System: Pump + Fan + Swing
**File:** `Testing Phase/04 pump_fan_swing.ino`

**Goal:** Integrate all three components and validate timing with the swing motor running concurrently alongside the fan.

Key finding: the swing runs **while the fan is already on**, not after it. Fan runs for 20 s, swing joins for 30 more seconds, both shut off together.

```
wait 20 s
→ PUMP ON   (10 s)
→ PUMP OFF
→ FAN ON    (20 s)
→ SWING ON  (30 s, fan still running)
→ FAN OFF + SWING OFF
→ done
```

---

### Final Product — Web Server with Independent Toggle Control
**File:** `smart_cooler_web_server.ino`

**Goal:** Replace the hardcoded sequence with user-driven, real-time control over WiFi.

Everything learned in Phases 1–4 carried forward:
- Active-low relay logic
- Safe initialisation (all relays HIGH at boot)
- Correct GPIO assignments

Added on top:
- ESP32 WiFi with dual-SSID fallback and auto-restart
- Embedded HTML/CSS/JS web UI (no external files, no SPIFFS)
- REST API (`/`, `/state`, `/control`)
- Boolean state tracking so the UI always reflects the true hardware state
- Any component can be turned on or off independently at any time

---

## Development Flow Summary

```mermaid
flowchart TD
    A["Phase 1\nRelay Test\n01 simple_relay_test.ino\n\nAll 4 relays toggled one by one\nConfirmed active-low logic"]
    B["Phase 2\nPump Only\n02 pump.ino\n\nPump ON/OFF loop\nConfirmed relay holds under load"]
    C["Phase 3\nPump + Fan\n03 pump_Fan.ino\n\nPump primes pad → Fan blows\nTwo-device handoff validated"]
    D["Phase 4\nFull System\n04 pump_fan_swing.ino\n\nPump + Fan + Swing together\nSwing runs concurrently with Fan"]
    E["Final Product\nWeb Server\nsmart_cooler_web_server.ino\n\nWiFi + REST API + Web UI\nIndependent toggle for each device"]

    A --> B --> C --> D --> E
```

---

## File Structure

```
Smart Cooler/
├── smart_cooler_web_server.ino   ← final production sketch
├── README.md
└── Testing Phase/
    ├── 01 simple_relay_test.ino  ← phase 1: relay verification
    ├── 02 pump.ino               ← phase 2: pump alone
    ├── 03 pump_Fan.ino           ← phase 3: pump + fan sequence
    └── 04 pump_fan_swing.ino     ← phase 4: all three components
```

---

## Libraries Used

| Library | Source | Purpose |
|---------|--------|---------|
| `WiFi.h` | ESP32 Arduino core (built-in) | WiFi connection management |
| `WebServer.h` | ESP32 Arduino core (built-in) | HTTP server on port 80 |

No external libraries required — everything ships with the ESP32 Arduino core.

---

## Built With

- **Hardware:** ESP32 + 4-channel relay module
- **Firmware:** Arduino IDE (C++)
- **Frontend:** Vanilla HTML / CSS / JavaScript embedded in firmware
- **Protocol:** HTTP REST over local WiFi
