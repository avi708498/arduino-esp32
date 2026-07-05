#include <SoftwareSerial.h>

SoftwareSerial BTSerial(2, 3); // RX | TX

void setup() {
  Serial.begin(9600);
  Serial.println("Enter AT commands:");
  BTSerial.begin(38400);  // HC-05 AT mode default speed is 38400
}

void loop() {
  if (BTSerial.available())
    Serial.write(BTSerial.read());

  if (Serial.available())
    BTSerial.write(Serial.read());
}


//AT+UART=9600,0,0  "This is to get back hc05 normal"
//AT+RESET 98D3:31:F96E40
//0025:07:024BB9
