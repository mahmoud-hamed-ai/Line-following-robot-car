const uint8_t ENA = 6;
const uint8_t IN1 = 5;
const uint8_t IN2 = 4;

const uint8_t ENB = 3;
const uint8_t IN3 = A2;
const uint8_t IN4 = 2;

const uint8_t SENSORS[2] = {12, 11};

const uint8_t LINE_ON = HIGH;

float LEFT_TRIM  = 0.89f;
float RIGHT_TRIM = 1.11f;

const int STRAIGHT_SPEED = 96;

const int SOFT_FAST = 115;
const int SOFT_SLOW = 34;

const int TURN_RIGHT_FAST = 198;
const int TURN_RIGHT_REV  = -100;

const int TURN_LEFT_FAST = 215;
const int TURN_LEFT_REV  = -110;

int lastTurnDir = 0;
unsigned long lastTurnMs = 0;

void setRightMotor(int spd) {
  spd = constrain(spd, -255, 255);
  if (spd > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, spd);
  } else if (spd < 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    analogWrite(ENA, -spd);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, 0);
  }
}

void setLeftMotor(int spd) {
  spd = constrain(spd, -255, 255);
  if (spd > 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite(ENB, spd);
  } else if (spd < 0) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    analogWrite(ENB, -spd);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
    analogWrite(ENB, 0);
  }
}

void drive(int leftSpd, int rightSpd) {
  setLeftMotor((int)(leftSpd * LEFT_TRIM));
  setRightMotor((int)(rightSpd * RIGHT_TRIM));
}

void setup() {
  Serial.begin(9600);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  for (int i = 0; i < 2; i++) {
    pinMode(SENSORS[i], INPUT);
  }
}

void loop() {
  int leftOn  = (digitalRead(SENSORS[0]) == LINE_ON) ? 1 : 0;
  int rightOn = (digitalRead(SENSORS[1]) == LINE_ON) ? 1 : 0;

  Serial.print("P12(L): ");
  Serial.print(leftOn);
  Serial.print(" | P11(R): ");
  Serial.println(rightOn);

  if (leftOn == 1 && rightOn == 1) {
    lastTurnDir = 0;
    drive(STRAIGHT_SPEED, STRAIGHT_SPEED);
  } else if (leftOn == 0 && rightOn == 1) {
    lastTurnDir = 1;
    lastTurnMs = millis();
    drive(SOFT_FAST, SOFT_SLOW);
  } else if (leftOn == 1 && rightOn == 0) {
    lastTurnDir = -1;
    lastTurnMs = millis();
    drive(SOFT_SLOW, SOFT_FAST);
  } else {