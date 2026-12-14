// Proof of Concept: H-brug motortest (DRV8833 op Arduino Nano ESP32)
const uint8_t MOTOR_L_IN1 = D5;
const uint8_t MOTOR_L_IN2 = D3;
const uint8_t MOTOR_R_IN1 = D9;
const uint8_t MOTOR_R_IN2 = D7;

void driveMotor(uint8_t in1, uint8_t in2, int speed) {
  speed = constrain(speed, -255, 255);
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
  Serial.begin(115200);
  pinMode(MOTOR_L_IN1, OUTPUT);
  pinMode(MOTOR_L_IN2, OUTPUT);
  pinMode(MOTOR_R_IN1, OUTPUT);
  pinMode(MOTOR_R_IN2, OUTPUT);
}

void loop() {
  Serial.println("Beide motoren vooruit...");
  driveMotor(MOTOR_L_IN1, MOTOR_L_IN2, 130);
  driveMotor(MOTOR_R_IN1, MOTOR_R_IN2, 130);
  delay(1500);

  Serial.println("Stop...");
  driveMotor(MOTOR_L_IN1, MOTOR_L_IN2, 0);
  driveMotor(MOTOR_R_IN1, MOTOR_R_IN2, 0);
  delay(1000);

  Serial.println("Draai rechts (links vooruit, rechts achteruit)...");
  driveMotor(MOTOR_L_IN1, MOTOR_L_IN2, 130);
  driveMotor(MOTOR_R_IN1, MOTOR_R_IN2, -130);
  delay(1500);

  Serial.println("Stop...");
  driveMotor(MOTOR_L_IN1, MOTOR_L_IN2, 0);
  driveMotor(MOTOR_R_IN1, MOTOR_R_IN2, 0);
  delay(2000);
}