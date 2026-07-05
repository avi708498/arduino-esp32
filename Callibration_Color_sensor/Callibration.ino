#include <Servo.h>
int S0 = 4;
int S1 = 5;
int S2 = 6;
int S3 = 7;
int sensorOut = 8;

void setup() {
  Serial.begin(115200);
  delay(1000);

  //TCS3200
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);


  digitalWrite(S0, HIGH);  // Scalling
  digitalWrite(S1, LOW);
}

void loop() {
  //RED read
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  delay(100);
  long R = pulseIn(sensorOut, LOW);
  //Blue read
  digitalWrite(S2,LOW);
  digitalWrite(S3,HIGH);
  delay(100);
  long B = pulseIn(sensorOut, LOW);
  //Green read
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  delay(100);
  long G = pulseIn(sensorOut, LOW);


  //Printing the value
  Serial.print("RED - ");
  Serial.print(R);
  Serial.print("   BLUE - ");
  Serial.print(B);
  Serial.print("   GREEN - ");
  Serial.println(G);
}