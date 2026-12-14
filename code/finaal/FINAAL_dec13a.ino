#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

// --- WiFi Access Point voor op je gsm ---
const char* AP_SSID = "Lijnvolger-Robot";
const char* AP_PASS = "12345678";

WebServer server(80);
Preferences prefs;

// --- Pindefinities (Arduino Nano ESP32) ---
const uint8_t MOTOR_L_IN1 = D5;
const uint8_t MOTOR_L_IN2 = D3;
const uint8_t MOTOR_R_IN1 = D9;
const uint8_t MOTOR_R_IN2 = D7;

const uint8_t PIN_BUTTON  = D4;
const uint8_t PIN_LED     = D10;

// Sensoren van links (A0) naar rechts (A7)
const uint8_t SENSOR_PINS[8] = {A0, A1, A2, A3, A4, A5, A6, A7};

// Positiegewichten volgens opdracht: -7 links, 0 midden, +7 rechts
const int WEIGHTS[8] = {-7, -5, -3, -1, 1, 3, 5, 7};

// --- Vaste regelcyclus volgens opdracht ---
const unsigned long CYCLE_US = 5000; // 5000 µs (vaste regelcyclus, niet instelbaar)

// --- Standaardwaarden volgens opdracht ---
int   baseSpeed  = 150;
int   maxSpeed   = 230;
float kp         = 12.0;
float ki         = 0.0;
float kd         = 6.0;
int   drempel    = 500;
int   instelpunt = 0;

// --- Kalibratie ---
int sensorMin[8] = {1800, 1800, 1800, 1800, 1800, 1800, 1800, 1800};
int sensorMax[8] = {4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000};

// --- Statusvariabelen ---
bool isRunning       = false;
bool isCalibrating   = false;
bool justCalibrated  = false;
unsigned long calEnd = 0;

float lastError            = 0;
float lastKnownSide        = 0; // Onthoudt duidelijk of lijn links (<0) of rechts (>0) was
float integral             = 0;
unsigned long lastCycleUs  = 0;
bool lastBtnState          = HIGH;

void driveMotor(uint8_t in1, uint8_t in2, int speed) {
  speed = constrain(speed, -maxSpeed, maxSpeed);
  if (speed > 0) {
    analogWrite(in1, speed);
    analogWrite(in2, 0);
  } else if (speed < 0) {
    analogWrite(in1, 0);
    analogWrite(in2, -speed);
  } else {
    analogWrite(in1, 0);
    analogWrite(in2, 0);
  }
}

void driveBoth(int speedL, int speedR) {
  driveMotor(MOTOR_L_IN1, MOTOR_L_IN2, speedL);
  driveMotor(MOTOR_R_IN1, MOTOR_R_IN2, speedR);
}

void stopRobot() {
  isRunning = false;
  isCalibrating = false;
  integral = 0;
  lastError = 0;
  driveBoth(0, 0);
  digitalWrite(PIN_LED, LOW);
}

void startRobot() {
  isCalibrating = false;
  justCalibrated = false;
  integral = 0;
  lastError = 0;
  lastKnownSide = 0;
  lastCycleUs = micros();
  isRunning = true;
  digitalWrite(PIN_LED, HIGH);
}

void startCalibration() {
  stopRobot();
  justCalibrated = false;
  for (int i = 0; i < 8; i++) {
    sensorMin[i] = 4095;
    sensorMax[i] = 0;
  }
  isCalibrating = true;
  calEnd = millis() + 4000;
}

void resetDefaults() {
  baseSpeed  = 150;
  maxSpeed   = 230;
  kp         = 12.0;
  ki         = 0.0;
  kd         = 6.0;
  drempel    = 500;
  instelpunt = 0;
  saveSettings();
}

void saveSettings() {
  prefs.begin("lijnvolger2", false);
  prefs.putInt("base", baseSpeed);
  prefs.putInt("max", maxSpeed);
  prefs.putFloat("kp", kp);
  prefs.putFloat("ki", ki);
  prefs.putFloat("kd", kd);
  prefs.putInt("dremp", drempel);
  prefs.putInt("setp", instelpunt);
  prefs.putBytes("smin", sensorMin, sizeof(sensorMin));
  prefs.putBytes("smax", sensorMax, sizeof(sensorMax));
  prefs.end();
}

void loadSettings() {
  prefs.begin("lijnvolger2", true);
  baseSpeed  = prefs.getInt("base", 150);
  maxSpeed   = prefs.getInt("max", 230);
  kp         = prefs.getFloat("kp", 12.0);
  ki         = prefs.getFloat("ki", 0.0);
  kd         = prefs.getFloat("kd", 6.0);
  drempel    = prefs.getInt("dremp", 500);
  instelpunt = prefs.getInt("setp", 0);
  if (prefs.getBytesLength("smin") == sizeof(sensorMin)) {
    prefs.getBytes("smin", sensorMin, sizeof(sensorMin));
    prefs.getBytes("smax", sensorMax, sizeof(sensorMax));
  }
  prefs.end();
}

String getStatusText() {
  if (isCalibrating) {
    long rest = (long)(calEnd - millis()) / 1000 + 1;
    if (rest < 1) rest = 1;
    return "KALIBREREN (" + String(rest) + "s)...";
  }
  if (isRunning) return "RIJDT";
  if (justCalibrated) return "GESTOPT (gekalibreerd)";
  return "GESTOPT";
}

String getStatusJson() {
  String dots = "";
  for (int i = 0; i < 8; i++) {
    int raw = analogRead(SENSOR_PINS[i]);
    int norm = constrain(map(raw, sensorMin[i], sensorMax[i], 0, 1000), 0, 1000);
    dots += (norm >= drempel) ? "1" : "0";
  }
  return "{\"st\":\"" + getStatusText() + "\",\"s\":\"" + dots + "\"}";
}

// --- Webpagina voor op je gsm ---
String buildHtml() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="nl">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Lijnvolger Bediening</title>
<style>
  body { font-family: system-ui, sans-serif; background:#121212; color:#f1f1f1; margin:0; padding:12px; }
  .sticky-top { position:sticky; top:0; z-index:10; background:#1e1e1e; border:1px solid #333; border-radius:14px; padding:12px; margin-bottom:14px; box-shadow:0 4px 12px rgba(0,0,0,0.5); }
  .card { background:#1e1e1e; border-radius:12px; padding:14px; margin-bottom:14px; }
  .row { display:flex; gap:10px; }
  .sensors { display:flex; justify-content:space-between; margin:10px 0 4px 0; padding:6px 8px; background:#121212; border-radius:8px; }
  .dot { width:24px; height:24px; border-radius:50%; background:#334155; display:flex; align-items:center; justify-content:center; font-size:0.7rem; color:#94a3b8; }
  .dot.on { background:#22c55e; color:#000; font-weight:bold; }
  button { flex:1; padding:16px 10px; font-size:1.05rem; font-weight:bold; border:none; border-radius:10px; cursor:pointer; }
  button:active { transform:scale(0.98); }
  .btn-start { background:#22c55e; color:#000; }
  .btn-stop  { background:#ef4444; color:#fff; }
  .btn-cal   { background:#3b82f6; color:#fff; width:100%; padding:13px; font-size:0.95rem; }
  .btn-save  { background:#eab308; color:#000; margin-top:12px; padding:13px; font-size:0.95rem; }
  .btn-reset { background:#475569; color:#fff; margin-top:12px; padding:13px; font-size:0.95rem; }
  label { display:flex; justify-content:space-between; margin-top:10px; font-size:0.95rem; }
  input[type=range] { width:100%; margin:6px 0; }
  .status { font-weight:bold; font-size:1.05rem; color:#38bdf8; margin-bottom:8px; text-align:center; }
  .fixed { color:#94a3b8; font-size:0.85rem; margin-top:10px; }
</style>
</head>
<body>
  <div class="sticky-top">
    <div class="status" id="st">Status: )rawliteral" + getStatusText() + R"rawliteral(</div>
    <div class="row">
      <button class="btn-start" onclick="act('/start')">&#9654; START</button>
      <button class="btn-stop" onclick="act('/stop')">&#9632; STOP</button>
    </div>
    <div class="sensors" id="sbar">
      <div class="dot" id="d0">L</div><div class="dot" id="d1">2</div><div class="dot" id="d2">3</div><div class="dot" id="d3">4</div>
      <div class="dot" id="d4">5</div><div class="dot" id="d5">6</div><div class="dot" id="d6">7</div><div class="dot" id="d7">R</div>
    </div>
  </div>

  <div class="card">
    <button class="btn-cal" onclick="act('/cal')">KALIBREER WIT/ZWART (4s)</button>
  </div>

  <div class="card">
    <label>basissnelheid: <span id="v_base">)rawliteral" + String(baseSpeed) + R"rawliteral(</span></label>
    <input type="range" min="0" max="255" step="5" value=")rawliteral" + String(baseSpeed) + R"rawliteral(" oninput="upd('base',this.value)">

    <label>maximale snelheid: <span id="v_max">)rawliteral" + String(maxSpeed) + R"rawliteral(</span></label>
    <input type="range" min="50" max="255" step="5" value=")rawliteral" + String(maxSpeed) + R"rawliteral(" oninput="upd('max',this.value)">

    <label>kp: <span id="v_kp">)rawliteral" + String(kp, 1) + R"rawliteral(</span></label>
    <input type="range" min="0" max="40" step="0.5" value=")rawliteral" + String(kp, 1) + R"rawliteral(" oninput="upd('kp',this.value)">

    <label>ki: <span id="v_ki">)rawliteral" + String(ki, 3) + R"rawliteral(</span></label>
    <input type="range" min="0" max="2" step="0.01" value=")rawliteral" + String(ki, 3) + R"rawliteral(" oninput="upd('ki',this.value)">

    <label>kd: <span id="v_kd">)rawliteral" + String(kd, 1) + R"rawliteral(</span></label>
    <input type="range" min="0" max="40" step="0.5" value=")rawliteral" + String(kd, 1) + R"rawliteral(" oninput="upd('kd',this.value)">

    <label>drempel (0-1000): <span id="v_dremp">)rawliteral" + String(drempel) + R"rawliteral(</span></label>
    <input type="range" min="100" max="900" step="25" value=")rawliteral" + String(drempel) + R"rawliteral(" oninput="upd('dremp',this.value)">

    <label>instelpunt (-7 t/m +7): <span id="v_setp">)rawliteral" + String(instelpunt) + R"rawliteral(</span></label>
    <input type="range" min="-7" max="7" step="1" value=")rawliteral" + String(instelpunt) + R"rawliteral(" oninput="upd('setp',this.value)">

    <div class="fixed">cyclus: 5000 &mu;s (vaste regelcyclus, niet instelbaar)</div>

    <div class="row">
      <button class="btn-save" onclick="msg('/save','Opgeslagen!')">OPSLAAN</button>
      <button class="btn-reset" onclick="resetAll()">STANDAARDWAARDEN</button>
    </div>
  </div>

<script>
function upd(k, v) {
  document.getElementById('v_' + k).innerText = v;
  fetch('/set?' + k + '=' + v);
}
function act(url) {
  fetch(url).then(r => r.text()).then(txt => {
    document.getElementById('st').innerText = 'Status: ' + txt;
  });
}
function msg(url, tekst) {
  fetch(url).then(() => { document.getElementById('st').innerText = 'Status: ' + tekst; });
}
function resetAll() {
  fetch('/reset').then(() => location.reload());
}
setInterval(() => {
  fetch('/status').then(r => r.json()).then(d => {
    document.getElementById('st').innerText = 'Status: ' + d.st;
    for (let i = 0; i < 8; i++) {
      let el = document.getElementById('d' + i);
      if (d.s[i] === '1') el.classList.add('on');
      else el.classList.remove('on');
    }
  }).catch(() => {});
}, 350);
</script>
</body>
</html>)rawliteral";
  return html;
}

void setupWebServer() {
  server.on("/", []() { server.send(200, "text/html", buildHtml()); });
  server.on("/status", []() { server.send(200, "application/json", getStatusJson()); });
  server.on("/start", []() { startRobot(); server.send(200, "text/plain", getStatusText()); });
  server.on("/stop",  []() { stopRobot();  server.send(200, "text/plain", getStatusText()); });
  server.on("/cal",   []() { startCalibration(); server.send(200, "text/plain", getStatusText()); });
  server.on("/save",  []() { saveSettings(); server.send(200, "text/plain", "OK"); });
  server.on("/reset", []() { resetDefaults(); server.send(200, "text/plain", "OK"); });

  server.on("/set", []() {
    if (server.hasArg("base"))  baseSpeed  = server.arg("base").toInt();
    if (server.hasArg("max"))   maxSpeed   = server.arg("max").toInt();
    if (server.hasArg("kp"))    kp         = server.arg("kp").toFloat();
    if (server.hasArg("ki"))    ki         = server.arg("ki").toFloat();
    if (server.hasArg("kd"))    kd         = server.arg("kd").toFloat();
    if (server.hasArg("dremp")) drempel    = server.arg("dremp").toInt();
    if (server.hasArg("setp"))  instelpunt = server.arg("setp").toInt();
    server.send(200, "text/plain", "OK");
  });

  server.begin();
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  pinMode(MOTOR_L_IN1, OUTPUT);
  pinMode(MOTOR_L_IN2, OUTPUT);
  pinMode(MOTOR_R_IN1, OUTPUT);
  pinMode(MOTOR_R_IN2, OUTPUT);
  driveBoth(0, 0);

  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  for (int i = 0; i < 8; i++) {
    pinMode(SENSOR_PINS[i], INPUT);
  }

  loadSettings();

  WiFi.softAP(AP_SSID, AP_PASS);
  setupWebServer();
}

void loop() {
  server.handleClient();

  bool btnState = digitalRead(PIN_BUTTON);
  if (lastBtnState == HIGH && btnState == LOW) {
    delay(30);
    if (digitalRead(PIN_BUTTON) == LOW) {
      if (isRunning) stopRobot();
      else startRobot();
    }
  }
  lastBtnState = btnState;

  if (isCalibrating) {
    digitalWrite(PIN_LED, (millis() / 150) % 2);
    for (int i = 0; i < 8; i++) {
      int v = analogRead(SENSOR_PINS[i]);
      if (v < sensorMin[i]) sensorMin[i] = v;
      if (v > sensorMax[i]) sensorMax[i] = v;
    }
    if ((long)(millis() - calEnd) >= 0) {
      isCalibrating = false;
      justCalibrated = true;
      digitalWrite(PIN_LED, LOW);
      for (int i = 0; i < 8; i++) {
        if (sensorMax[i] <= sensorMin[i] + 100) {
          sensorMin[i] = 1800;
          sensorMax[i] = 4000;
        }
      }
      saveSettings();
    }
    return;
  }

  if (!isRunning) return;

  // Vaste regelcyclus van 5000 µs (5 ms)
  unsigned long nowUs = micros();
  if (nowUs - lastCycleUs < CYCLE_US) return;
  lastCycleUs = nowUs;

  long weightedSum = 0;
  int activeCount = 0;

  for (int i = 0; i < 8; i++) {
    int raw = analogRead(SENSOR_PINS[i]);
    int norm = map(raw, sensorMin[i], sensorMax[i], 0, 1000);
    norm = constrain(norm, 0, 1000);

    if (norm >= drempel) {
      weightedSum += WEIGHTS[i];
      activeCount++;
    }
  }

  if (activeCount > 0) {
    float positie = (float)weightedSum / activeCount;
    float error = positie - instelpunt;

    if (error <= -1.0) lastKnownSide = -1;
    else if (error >= 1.0) lastKnownSide = 1;

    integral = constrain(integral + error, -300.0, 300.0);
    float derivative = error - lastError;
    int correction = (int)((kp * error) + (ki * integral) + (kd * derivative));
    lastError = error;

    driveBoth(baseSpeed + correction, baseSpeed - correction);
  } else {
    // Lijn kwijt in scherpe bocht: draai sneller ter plaatse in de laatst bekende richting
    if (lastKnownSide < 0) {
      driveBoth(-150, 170); // Scherp naar links draaien
    } else if (lastKnownSide > 0) {
      driveBoth(170, -150); // Scherp naar rechts draaien
    } else {
      driveBoth(0, 0);
    }
  }
}