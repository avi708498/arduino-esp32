// === 4WD Bluetooth Car (Arduino Nano + 2 L298N + HC-05) ===
// Runs motors only while Bluetooth button is pressed

// === Front Motor Driver (connected to D7, D6, D5, D4) ===
#define F_IN1 9
#define F_IN2 12
#define F_IN3 8
#define F_IN4 13

#define ENA 9   // Speed Motor A
#define ENB 10  // Speed Motor B

char command;
// unsigned long lastCommandTime = 0;
// const unsigned long stopDelay = 100;  // stop if no command for 100 ms

void setup() {
  Serial.begin(9600);  // Bluetooth via HC-05

  int motorPins[] = {
    F_IN1,
    F_IN2,
    F_IN3,
    F_IN4,
  };
  for (int i = 0; i < 4; i++) pinMode(motorPins[i], OUTPUT);

  stopAll();
  Serial.println("Bluetooth Car Ready... Waiting for commands");
}

void loop() {


  if (Serial.available()) {

    command = Serial.read();
    Serial.println(command);
    if (command == 'F') moveForward();
    else if (command == 'B') moveBackward();
    else if (command == 'L') turnLeft();
    else if (command == 'R') turnRight();
    else stopAll();  // any unknown input stops motors
  }
}

// // === Movement Functions ===

void moveForward() {
  // Front motors forward
  digitalWrite(F_IN1, LOW);
  digitalWrite(F_IN2, HIGH);
  digitalWrite(F_IN3, HIGH);
  digitalWrite(F_IN4, LOW);
  analogWrite(ENA, 235);
  analogWrite(ENB, 255);
}

void moveBackward() {
  // Front motors backward
  digitalWrite(F_IN1, HIGH);
  digitalWrite(F_IN2, LOW);
  digitalWrite(F_IN3, LOW);
  digitalWrite(F_IN4, HIGH);
  analogWrite(ENA, 245);
  analogWrite(ENB, 235);
}

void turnLeft() {
  // Left motor stop
  analogWrite(ENA, 245);
  analogWrite(ENB, 255);
  digitalWrite(F_IN1, HIGH);
  digitalWrite(F_IN2, LOW);

  // Right motor stop
  digitalWrite(F_IN3, HIGH);
  digitalWrite(F_IN4, LOW);
}
void turnRight() {
  // Left motor forward
  analogWrite(ENA, 245);
  analogWrite(ENB, 255);
  digitalWrite(F_IN1, LOW);
  digitalWrite(F_IN2, HIGH);

  // Right motor forward
  digitalWrite(F_IN3, LOW);
  digitalWrite(F_IN4, HIGH);
}

void stopAll() {
  int pins[] = {
    F_IN1,
    F_IN2,
    F_IN3,
    F_IN4,
  };
  for (int i = 0; i < 4; i++) digitalWrite(pins[i], LOW);
}
