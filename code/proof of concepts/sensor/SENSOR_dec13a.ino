// Proof of Concept: 8-kanaals analoge IR-sensortest (Arduino Nano ESP32)
const uint8_t SENSOR_PINS[8] = {A0, A1, A2, A3, A4, A5, A6, A7};

void setup() {
  Serial.begin(115200);
  analogReadResolution(12); // 12-bit ADC: waarden van 0 t/m 4095

  for (int i = 0; i < 8; i++) {
    pinMode(SENSOR_PINS[i], INPUT);
  }
}

void loop() {
  for (int i = 0; i < 8; i++) {
    int val = analogRead(SENSOR_PINS[i]);
    Serial.print("S");
    Serial.print(i + 1);
    Serial.print(":");
    Serial.print(val);
    Serial.print("\t");
  }
  Serial.println();
  delay(150);
}