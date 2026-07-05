#include <Servo.h>

// ---------- TCS3200 Pins (Arduino Uno) ---------- //
int S0 = 4;
int S1 = 5;
int S2 = 6;
int S3 = 7;
int sensorOut = 8;
int IR = 12;
int LED = 11;


// Raw pulses
unsigned long redRaw, greenRaw, blueRaw;

// RGB values (0–100)
int R, G, B;

// ---------- Servo & L298 Motor Driver Pins ---------- //
Servo myservoL;
Servo myservoR;

int servoPinL = 9;   // Servo signal pin
int servoPinR = 10;  // Servo signal pin



void setup() {
  Serial.begin(9600);

  // TCS3200 setup
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(LED, OUTPUT);
  pinMode(sensorOut, INPUT);
  pinMode(IR, INPUT);

  digitalWrite(S0, HIGH);  // 20% scaling
  digitalWrite(S1, LOW);

  // Servo setup
  myservoL.attach(servoPinL);
  myservoL.write(0);
  myservoR.attach(servoPinR);
  myservoR.write(0);



  Serial.println("Arduino UNO System Started...");
}

// ----------------------------------------------------
// colour() FUNCTION
// ----------------------------------------------------
String colour() {

  // Read RED
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  delay(100);
  redRaw = pulseIn(sensorOut, LOW);

  // Read GREEN
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  delay(100);
  greenRaw = pulseIn(sensorOut, LOW);

  // Read BLUE
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  delay(100);
  blueRaw = pulseIn(sensorOut, LOW);

  // Map values to 0–100
  R = map(redRaw, 17, 213, 100, 0);
  G = map(greenRaw, 18, 240, 100, 0);
  B = map(blueRaw, 16, 206, 100, 0);

  R = constrain(R, 0, 100);
  G = constrain(G, 0, 100);
  B = constrain(B, 0, 100);

  // Decide colour
  if (digitalRead(IR) == LOW) {
    if (R > B && R > G) return "RED";
    if (G > R && G > B) return "GREEN";
    if (B > G && B > R) return "BLUE";
  }



  return "UNKNOWN";
}

// ----------------------------------------------------
// LOOP
// ----------------------------------------------------
void loop() {
  String C = colour();

  Serial.print("Detected: ");
  Serial.print(C);
  Serial.print(" | R:");
  Serial.print(R);
  Serial.print(" G:");
  Serial.print(G);
  Serial.print(" B:");
  Serial.println(B);

  // ---------- SERVO CONTROL ----------
  if (C == "RED") {
    // analogWrite(ENA,100);
    myservoL.write(0);
    myservoR.write(0);
    digitalWrite(LED, HIGH);
  // } else if (C == "BLUE") {

  //   myservoL.write(90);
  //   myservoR.write(90);
  // } else if (C == "GREEN") {

  //   myservoL.write(90);
  //   myservoR.write(90);
  } else {
    myservoL.write(90);
    myservoR.write(90);
    digitalWrite(LED, LOW);  // UNKNOWN → 0°
  }
}
