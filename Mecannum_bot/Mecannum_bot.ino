
// === Front Motor Driver ===
#define F_IN1 7
#define F_IN2 6
#define F_IN3 5
#define F_IN4 4

// === Rear Motor Driver ===
#define R_IN1 12
#define R_IN2 8
#define R_IN3 10
#define R_IN4 11

char command;

void setup() {
  Serial.begin(9600);   // USB Debug

  int motorPins[] = { F_IN1, F_IN2, F_IN3, F_IN4, R_IN1, R_IN2, R_IN3, R_IN4 };
  for (int i = 0; i < 8; i++) pinMode(motorPins[i], OUTPUT);

  stopAll();
  Serial.println("Bluetooth Car Ready... Waiting for commands");
}

void loop() {
  if (Serial.available()) {
    Serial.print("CMD: ");
    Serial.println(command);

    if (command == 'F') moveForward();
    else if (command == 'B') moveBackward();
    else if (command == 'L') turnLeft();
    else if (command == 'R') turnRight();
    else stopAll();
  }
}

// === Movement Functions ===

void moveForward() {
  digitalWrite(F_IN1, LOW);  digitalWrite(F_IN2, HIGH);
  digitalWrite(F_IN3, LOW);  digitalWrite(F_IN4, HIGH);

  digitalWrite(R_IN1, HIGH); digitalWrite(R_IN2, LOW);
  digitalWrite(R_IN3, HIGH); digitalWrite(R_IN4, LOW);
}

void moveBackward() {
  digitalWrite(F_IN1, HIGH); digitalWrite(F_IN2, LOW);
  digitalWrite(F_IN3, HIGH); digitalWrite(F_IN4, LOW);

  digitalWrite(R_IN1, LOW);  digitalWrite(R_IN2, HIGH);
  digitalWrite(R_IN3, LOW);  digitalWrite(R_IN4, HIGH);
}

void turnLeft() {
  digitalWrite(F_IN1, LOW);  digitalWrite(F_IN2, HIGH);
  digitalWrite(F_IN3, HIGH); digitalWrite(F_IN4, LOW);

  digitalWrite(R_IN1, HIGH); digitalWrite(R_IN2, LOW);
  digitalWrite(R_IN3, LOW);  digitalWrite(R_IN4, HIGH);
}

void turnRight() {
  digitalWrite(F_IN1, HIGH); digitalWrite(F_IN2, LOW);
  digitalWrite(F_IN3, LOW);  digitalWrite(F_IN4, HIGH);

  digitalWrite(R_IN1, LOW);  digitalWrite(R_IN2, HIGH);
  digitalWrite(R_IN3, HIGH); digitalWrite(R_IN4, LOW);
}

void stopAll() {
  int pins[] = { F_IN1, F_IN2, F_IN3, F_IN4, R_IN1, R_IN2, R_IN3, R_IN4 };
  for (int i = 0; i < 8; i++) digitalWrite(pins[i], LOW);
}
