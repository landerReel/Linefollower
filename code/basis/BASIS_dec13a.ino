// Basisversie: Lijnvolger met proportionele regeling (zonder WiFi)
const uint8_t MOTOR_L_IN1 = D5;
const uint8_t MOTOR_L_IN2 = D3;
const uint8_t MOTOR_R_IN1 = D9;
const uint8_t MOTOR_R_IN2 = D7;

const uint8_t SENSOR_PINS[8] = {A0, A1, A2, A3, A4, A5, A6, A7};
const int WEIGHTS[8] = {-7, -5, -3, -1, 1, 3, 5, 7};

const int BASE_SPEED = 110;
const int MAX_SPEED  = 200;
const float KP       = 14.0;
const int DREMPEL    = 2900; // Ruwe 12-bit drempel tussen wit en zwart

void driveMotor(uint8_t in1, uint8_t in2, int speed) {
  speed = constrain(speed, -MAX_SPEED, MAX_SPEED);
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

void setup() {
  analogReadResolution(12);
  pinMode(MOTOR_L_IN1, OUTPUT);
  pinMode(MOTOR_L_IN2, OUTPUT);
  pinMode(MOTOR_R_IN1, OUTPUT);
  pinMode(MOTOR_R_IN2, OUTPUT);
  for (int i = 0; i < 8; i++) {
    pinMode(SENSOR_PINS[i], INPUT);
  }
  delay(1500); // Korte wachttijd na aanzetten
}

void loop() {
  long weightedSum = 0;
  int activeCount = 0;

  for (int i = 0; i < 8; i++) {
    if (analogRead(SENSOR_PINS[i]) >= DREMPEL) {
      weightedSum += WEIGHTS[i];
      activeCount++;
    }
  }

  if (activeCount > 0) {
    float error = (float)weightedSum / activeCount;
    int correction = (int)(KP * error);
    driveMotor(MOTOR_L_IN1, MOTOR_L_IN2, BASE_SPEED + correction);
    driveMotor(MOTOR_R_IN1, MOTOR_R_IN2, BASE_SPEED - correction);
  } else {
    driveMotor(MOTOR_L_IN1, MOTOR_L_IN2, 0);
    driveMotor(MOTOR_R_IN1, MOTOR_R_IN2, 0);
  }
}