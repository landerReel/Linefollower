// Proof of Concept: Hardware-interrupt op drukknop (D4 -> GND)
const uint8_t PIN_BUTTON = D4;
const uint8_t PIN_LED    = D10;

volatile bool isRunning = false;
volatile unsigned long lastInterruptMs = 0;

void IRAM_ATTR handleButtonInterrupt() {
  unsigned long now = millis();
  if (now - lastInterruptMs > 200) { // 200 ms debounce tegen contactdender
    isRunning = !isRunning;
    lastInterruptMs = now;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  attachInterrupt(digitalPinToInterrupt(PIN_BUTTON), handleButtonInterrupt, FALLING);
}

void loop() {
  digitalWrite(PIN_LED, isRunning ? HIGH : LOW);
  Serial.println(isRunning ? "Status: ACTIEF (RIJDT)" : "Status: GESTOPT");
  delay(250);
}