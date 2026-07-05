#include <SoftwareSerial.h>
///Reciver Sumo
SoftwareSerial bt(2, 3); // RX, TX

// === L298 Motor Shield pins ===
#define ENA 10   // PWM Motor A
#define IN1 12
#define IN2 9

#define ENB 11   // PWM Motor B
#define IN3 8
#define IN4 13

// === Data packet ===
struct PacketData
{
  byte x;   // joystick X
  byte y;   // joystick Y
  byte buttons;
};

PacketData data;

// Convert 0–254 → -127 to +127
int joy(byte v)
{
  return (int)v - 127;
}

void setup()
{
  bt.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

// Drive motor A
void motorA(int speed)
{
  speed = constrain(speed, -255, 255);
  analogWrite(ENA, abs(speed));

  if (speed > 0)
  {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  }
  else if (speed < 0)
  {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }
  else
  {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }
}

// Drive motor B
void motorB(int speed)
{
  speed = constrain(speed, -255, 255);
  analogWrite(ENB, abs(speed));

  if (speed > 0)
  {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }
  else if (speed < 0)
  {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }
  else
  {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
}

void loop()
{
  if (bt.available() >= sizeof(PacketData))
  {
    bt.readBytes((byte*)&data, sizeof(data));

    int x = joy(data.x);   // steering
    int y = joy(data.y);   // speed

    // Dead zone
    if (abs(x) < 10) x = 0;
    if (abs(y) < 10) y = 0;

    // Differential drive
    int leftSpeed  = y + x;
    int rightSpeed = y - x;

    leftSpeed  = constrain(leftSpeed,  -255, 255);
    rightSpeed = constrain(rightSpeed, -255, 255);

    motorA(leftSpeed);
    motorB(rightSpeed);
  }
}
