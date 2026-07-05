#define JOY_X A0
#define JOY_Y A1
#define JOY_BTN 2   // optional

void setup() {
  Serial.begin(9600);

  pinMode(JOY_BTN, INPUT_PULLUP);

  Serial.println("Joystick Calibration Started");
  Serial.println("Move joystick in all directions");
  Serial.println("Press button to see its state");
  Serial.println("--------------------------------");
}

void loop() {
  int xVal = analogRead(JOY_X);
  int yVal = analogRead(JOY_Y);
  int btnVal = digitalRead(JOY_BTN);

  Serial.print("X: ");
  Serial.print(xVal);
  Serial.print(" | Y: ");
  Serial.print(yVal);
  Serial.print(" | Button: ");
  Serial.println(btnVal == LOW ? "PRESSED" : "RELEASED");

  delay(200);
}
