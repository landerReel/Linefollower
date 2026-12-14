#include <Preferences.h>

Preferences prefs;

// --- Pindefinities (Arduino Nano ESP32) ---
const uint8_t MOTOR_L_IN1 = D5;
const uint8_t MOTOR_L_IN2 = D3;
const uint8_t MOTOR_R_IN1 = D9;
const uint8_t MOTOR_R_IN2 = D7;
const uint8_t PIN_BUTTON  = D4;
const uint8_t PIN_LED     = D10;

const uint8_t SENSOR_PINS[8] = {A0, A1, A2, A3, A4, A5, A6, A7};
const int WEIGHTS[8] = {-7, -5, -3, -1, 1, 3, 5, 7};

// --- Instelbare parameters (opgeslagen in flash/Preferences) ---
int baseSpeed           = 150;
float kp                = 15.0;
float ki                = 0.0;
float kd                = 8.0;
unsigned long cycleTime = 5000; // Instelbare cyclustijd in µs
int drempel             = 500;

int sensorMin[8] = {1800, 1800, 1800, 1800, 1800, 1800, 1800, 1800};
int sensorMax[8] = {4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000};

// --- Status & Interrupt ---
volatile bool toggleRequest = false;
volatile unsigned long lastIsrMs = 0;
bool isRunning = false;

float lastError = 0;
float integral  = 0;
unsigned long lastCycleUs = 0;

void IRAM_ATTR onButtonPress() {
  unsigned long now = millis();
  if (now - lastIsrMs > 200) {
    toggleRequest = true;
    lastIsrMs = now;
  }
}

void driveMotor(uint8_t in1, uint8_t in2, int speed) {
  speed = constrain(speed, -255, 255);
  if (speed > 0) { analogWrite(in1, speed); analogWrite(in2, 0); }
  else if (speed < 0) { analogWrite(in1, 0); analogWrite(in2, -speed); }
  else { analogWrite(in1, 0); analogWrite(in2, 0); }
}

void driveBoth(int l, int r) {
  driveMotor(MOTOR_L_IN1, MOTOR_L_IN2, l);
  driveMotor(MOTOR_R_IN1, MOTOR_R_IN2, r);
}

void saveParams() {
  prefs.begin("basis", false);
  prefs.putInt("base", baseSpeed);
  prefs.putFloat("kp", kp);
  prefs.putFloat("ki", ki);
  prefs.putFloat("kd", kd);
  prefs.putULong("cyc", cycleTime);
  prefs.putBytes("smin", sensorMin, sizeof(sensorMin));
  prefs.putBytes("smax", sensorMax, sizeof(sensorMax));
  prefs.end();
  Serial.println("Parameters opgeslagen in flash.");
}

void loadParams() {
  prefs.begin("basis", true);
  baseSpeed = prefs.getInt("base", 150);
  kp        = prefs.getFloat("kp", 15.0);
  ki        = prefs.getFloat("ki", 0.0);
  kd        = prefs.getFloat("kd", 8.0);
  cycleTime = prefs.getULong("cyc", 5000);
  if (prefs.getBytesLength("smin") == sizeof(sensorMin)) {
    prefs.getBytes("smin", sensorMin, sizeof(sensorMin));
    prefs.getBytes("smax", sensorMax, sizeof(sensorMax));
  }
  prefs.end();
}

void printDebug() {
  Serial.print("Running: "); Serial.print(isRunning);
  Serial.print(" | Base: "); Serial.print(baseSpeed);
  Serial.print(" | Kp: ");   Serial.print(kp);
  Serial.print(" | Ki: ");   Serial.print(ki);
  Serial.print(" | Kd: ");   Serial.print(kd);
  Serial.print(" | Cyclus(us): "); Serial.print(cycleTime);
  Serial.print(" | Sensoren: ");
  for (int i = 0; i < 8; i++) {
    int norm = constrain(map(analogRead(SENSOR_PINS[i]), sensorMin[i], sensorMax[i], 0, 1000), 0, 1000);
    Serial.print(norm); Serial.print(" ");
  }
  Serial.println();
}

void calibrateSensors() {
  isRunning = false;
  driveBoth(0, 0);
  Serial.println("Kalibreren (4s)...");
  for (int i = 0; i < 8; i++) { sensorMin[i] = 4095; sensorMax[i] = 0; }
  unsigned long endMs = millis() + 4000;
  while (millis() < endMs) {
    for (int i = 0; i < 8; i++) {
      int v = analogRead(SENSOR_PINS[i]);
      if (v < sensorMin[i]) sensorMin[i] = v;
      if (v > sensorMax[i]) sensorMax[i] = v;
    }
  }
  saveParams();
  Serial.println("Kalibratie klaar.");
}

void handleSerial() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();

  if (cmd == "start")      { isRunning = true; integral = 0; lastError = 0; Serial.println("START"); }
  else if (cmd == "stop")  { isRunning = false; driveBoth(0, 0); Serial.println("STOP"); }
  else if (cmd == "cal")   { calibrateSensors(); }
  else if (cmd == "debug") { printDebug(); }
  else if (cmd == "save")  { saveParams(); }
  else if (cmd.startsWith("base "))   { baseSpeed = cmd.substring(5).toInt(); Serial.println("base aangepast"); }
  else if (cmd.startsWith("kp "))     { kp = cmd.substring(3).toFloat(); Serial.println("kp aangepast"); }
  else if (cmd.startsWith("ki "))     { ki = cmd.substring(3).toFloat(); Serial.println("ki aangepast"); }
  else if (cmd.startsWith("kd "))     { kd = cmd.substring(3).toFloat(); Serial.println("kd aangepast"); }
  else if (cmd.startsWith("cyclus ")) { cycleTime = cmd.substring(7).toInt(); Serial.println("cyclus aangepast"); }
  else {
    Serial.println("Commando's: start | stop | cal | debug | save | base <n> | kp <n> | ki <n> | kd <n> | cyclus <us>");
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(MOTOR_L_IN1, OUTPUT); pinMode(MOTOR_L_IN2, OUTPUT);
  pinMode(MOTOR_R_IN1, OUTPUT); pinMode(MOTOR_R_IN2, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_BUTTON), onButtonPress, FALLING);
  loadParams();
  Serial.println("Basisprogramma klaar. Typ 'debug' of 'start'.");
}

void loop() {
  handleSerial();

  if (toggleRequest) {
    toggleRequest = false;
    isRunning = !isRunning;
    integral = 0;
    lastError = 0;
    if (!isRunning) driveBoth(0, 0);
  }

  digitalWrite(PIN_LED, isRunning ? HIGH : LOW);
  if (!isRunning) return;

  unsigned long nowUs = micros();
  if (nowUs - lastCycleUs < cycleTime) return;
  lastCycleUs = nowUs;

  long weightedSum = 0;
  int activeCount = 0;
  for (int i = 0; i < 8; i++) {
    int norm = constrain(map(analogRead(SENSOR_PINS[i]), sensorMin[i], sensorMax[i], 0, 1000), 0, 1000);
    if (norm >= drempel) {
      weightedSum += WEIGHTS[i];
      activeCount++;
    }
  }

  if (activeCount > 0) {
    float error = (float)weightedSum / activeCount;
    integral = constrain(integral + error, -300.0, 300.0);
    float derivative = error - lastError;
    int correction = (int)((kp * error) + (ki * integral) + (kd * derivative));
    lastError = error;
    driveBoth(baseSpeed + correction, baseSpeed - correction);
  } else {
    driveBoth(0, 0);
  }
}