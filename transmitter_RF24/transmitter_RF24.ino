#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(9, 10); // CE, CSN
const byte address[6] = "00001";

struct DataPacket {
  int x;
  int y;
};

DataPacket data;

void setup() {
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();
}

void loop() {
  data.x = analogRead(A0);
  data.y = analogRead(A1);

  radio.write(&data, sizeof(data));
  delay(10);
}