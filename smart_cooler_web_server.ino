#include <WiFi.h>
#include <WebServer.h>

// WiFi credentials with fallback
const char* ssid1     = "crazyyy";
const char* password1 = "420420420";
const char* ssid2     = "Crazzyyy";
const char* password2 = "420420420";

// Your GPIO pins - update these!
#define RELAY_PUMP  26
#define RELAY_FAN   25
#define RELAY_SWING 27

WebServer server(80);

// State tracking
bool pumpState  = false;
bool fanState   = false;
bool swingState = false;

// ── Connect WiFi with fallback ────────────────────────────
void connectWiFi() {
  Serial.println("Trying crazyyy...");
  WiFi.begin(ssid1, password1);
  
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 20) {
    delay(500);
    Serial.print(".");
    tries++;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\ncrazyyy failed! Trying Crazzyyy...");
    WiFi.begin(ssid2, password2);
    tries = 0;
    while (WiFi.status() != WL_CONNECTED && tries < 20) {
      delay(500);
      Serial.print(".");
      tries++;
    }
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected! IP: " + WiFi.localIP().toString());
  } else {
    Serial.println("\nBoth WiFi failed! Restarting...");
    ESP.restart();
  }
}

// ── Web UI ────────────────────────────────────────────────
const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Smart Cooler</title>
  <style>
    * { box-sizing: border-box; margin: 0; padding: 0; }
    body {
      font-family: 'Segoe UI', sans-serif;
      background: linear-gradient(135deg, #0a1f0a, #0d2b0d, #0f3d0f);
      min-height: 100vh;
      display: flex;
      align-items: center;
      justify-content: center;
    }
    .card {
      background: rgba(255,255,255,0.05);
      backdrop-filter: blur(10px);
      border: 1px solid rgba(100,255,100,0.15);
      border-radius: 28px;
      padding: 36px 28px;
      width: 340px;
      box-shadow: 0 25px 50px rgba(0,0,0,0.5);
    }
    h2 {
      text-align: center;
      color: #7fff7f;
      font-size: 24px;
      margin-bottom: 6px;
    }
    .subtitle {
      text-align: center;
      color: rgba(150,255,150,0.4);
      font-size: 13px;
      margin-bottom: 32px;
    }
    .ctrl {
      display: flex;
      align-items: center;
      justify-content: space-between;
      background: rgba(0,255,100,0.07);
      border-radius: 16px;
      padding: 18px 20px;
      margin-bottom: 14px;
      border: 1px solid rgba(0,255,100,0.1);
    }
    .ctrl-label {
      display: flex;
      align-items: center;
      gap: 12px;
      color: white;
      font-size: 16px;
      font-weight: 600;
    }
    .icon {
      width: 36px;
      height: 36px;
      border-radius: 10px;
      background: rgba(0,255,100,0.15);
      display: flex;
      align-items: center;
      justify-content: center;
      font-size: 18px;
      font-style: normal;
    }
    .toggle {
      position: relative;
      width: 56px;
      height: 30px;
    }
    .toggle input { display: none; }
    .slider {
      position: absolute;
      inset: 0;
      background: rgba(255,255,255,0.15);
      border-radius: 30px;
      cursor: pointer;
      transition: all 0.3s;
    }
    .slider:before {
      content: '';
      position: absolute;
      width: 24px; height: 24px;
      left: 3px; top: 3px;
      background: white;
      border-radius: 50%;
      transition: transform 0.3s;
      box-shadow: 0 2px 6px rgba(0,0,0,0.3);
    }
    input:checked + .slider { background: #00c853; }
    input:checked + .slider:before { transform: translateX(26px); }
    .status {
      text-align: center;
      color: rgba(150,255,150,0.5);
      font-size: 12px;
      margin-top: 20px;
    }
  </style>
</head>
<body>
<div class="card">
  <h2>* Smart Cooler</h2>
  <p class="subtitle">Unique Air Cooler &bull; ESP32</p>

  <div class="ctrl">
    <div class="ctrl-label">
      <div class="icon">FAN</div> Fan
    </div>
    <label class="toggle">
      <input type="checkbox" id="chk-fan" onchange="toggle('fan',this.checked)">
      <span class="slider"></span>
    </label>
  </div>

  <div class="ctrl">
    <div class="ctrl-label">
      <div class="icon">SWG</div> Swing
    </div>
    <label class="toggle">
      <input type="checkbox" id="chk-swing" onchange="toggle('swing',this.checked)">
      <span class="slider"></span>
    </label>
  </div>

  <div class="ctrl">
    <div class="ctrl-label">
      <div class="icon">PMP</div> Pump
    </div>
    <label class="toggle">
      <input type="checkbox" id="chk-pump" onchange="toggle('pump',this.checked)">
      <span class="slider"></span>
    </label>
  </div>

  <p class="status" id="status">Loading...</p>
</div>

<script>
  fetch('/state').then(r=>r.json()).then(s=>{
    document.getElementById('chk-fan').checked   = s.fan;
    document.getElementById('chk-swing').checked = s.swing;
    document.getElementById('chk-pump').checked  = s.pump;
    document.getElementById('status').innerText  = 'Connected';
  });

  function toggle(name, val) {
    fetch('/control?name='+name+'&val='+(val?1:0))
      .then(r=>r.json())
      .then(s=>{
        document.getElementById('status').innerText = name.toUpperCase() + ' ' + (val?'ON':'OFF');
      });
  }
</script>
</body>
</html>
)rawliteral";

// ── Handlers ──────────────────────────────────────────────
void handleRoot() {
  server.send(200, "text/html", htmlPage);
}

void handleControl() {
  String name = server.arg("name");
  bool   val  = server.arg("val") == "1";

  if (name == "fan")   { fanState   = val; digitalWrite(RELAY_FAN,   val ? LOW : HIGH); }
  if (name == "swing") { swingState = val; digitalWrite(RELAY_SWING, val ? LOW : HIGH); }
  if (name == "pump")  { pumpState  = val; digitalWrite(RELAY_PUMP,  val ? LOW : HIGH); }

  String json = "{\"fan\":"   + String(fanState)   +
                ",\"swing\":" + String(swingState) +
                ",\"pump\":"  + String(pumpState)  + "}";
  server.send(200, "application/json", json);
}

void handleState() {
  String json = "{\"fan\":"   + String(fanState)   +
                ",\"swing\":" + String(swingState) +
                ",\"pump\":"  + String(pumpState)  + "}";
  server.send(200, "application/json", json);
}

// ── Setup ─────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);

  pinMode(RELAY_FAN,   OUTPUT); digitalWrite(RELAY_FAN,   HIGH);
  pinMode(RELAY_SWING, OUTPUT); digitalWrite(RELAY_SWING, HIGH);
  pinMode(RELAY_PUMP,  OUTPUT); digitalWrite(RELAY_PUMP,  HIGH);

  connectWiFi();

  server.on("/",        handleRoot);
  server.on("/control", handleControl);
  server.on("/state",   handleState);
  server.begin();
  Serial.println("Web server started!");
}

void loop() {
  server.handleClient();
}