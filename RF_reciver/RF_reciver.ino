#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(9, 10);
const byte address[6] = "00001";

struct DataPacket {
  int x;
  int y;
};

DataPacket data;

void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();
}

void loop() {
  if (radio.available()) {
    radio.read(&data, sizeof(data));

    Serial.print("X: ");
    Serial.print(data.x);
    Serial.print("  Y: ");
    Serial.println(data.y);
  }
}