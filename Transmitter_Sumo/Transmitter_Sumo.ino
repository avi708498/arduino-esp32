// Joystick shield buttons
#define BTN_A 2
#define BTN_B 3
#define BTN_C 4
#define BTN_D 5
#define BTN_E 6
#define BTN_F 7
//Reciver Sumo
struct PacketData
{
  byte x;
  byte y;
  byte buttons;
};

PacketData data;

byte mapJoy(int v)
{
  if (v > 530) return map(v, 530, 1023, 127, 254);
  if (v < 500) return map(v, 500, 0, 127, 0);
  return 127;
}

void setup()
{
  Serial.begin(9600);   // Bluetooth on pins 0 & 1

  pinMode(BTN_A, INPUT_PULLUP);
  pinMode(BTN_B, INPUT_PULLUP);
  pinMode(BTN_C, INPUT_PULLUP);
  pinMode(BTN_D, INPUT_PULLUP);
  pinMode(BTN_E, INPUT_PULLUP);
  pinMode(BTN_F, INPUT_PULLUP);
}

void loop()
{
  data.x = mapJoy(analogRead(A0));
  data.y = mapJoy(analogRead(A1));

  data.buttons = 0;
  if (!digitalRead(BTN_A)) data.buttons |= (1 << 0);
  if (!digitalRead(BTN_B)) data.buttons |= (1 << 1);
  if (!digitalRead(BTN_C)) data.buttons |= (1 << 2);
  if (!digitalRead(BTN_D)) data.buttons |= (1 << 3);
  if (!digitalRead(BTN_E)) data.buttons |= (1 << 4);
  if (!digitalRead(BTN_F)) data.buttons |= (1 << 5);

  Serial.write((byte*)&data, sizeof(data));
  delay(15);
}
