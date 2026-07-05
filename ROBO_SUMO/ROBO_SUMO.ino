#include <SoftwareSerial.h>

SoftwareSerial bt(2, 3); // RX, TX

// ===== Motor pins (DIR ONLY – digital) =====
// Front Left
#define M1_A 9
#define M1_B 12

// Front Right
#define M2_A 8
#define M2_B 13

// // Rear Left
// #define M3_A 10
// #define M3_B 11

// // Rear Right
// #define M4_A 12
// #define M4_B 13

// ===== Data packet =====
struct PacketData
{
  byte x;
  byte y;
  byte buttons;
};

PacketData data;

// Simple motor control (digital only)
void motor(int a, int b, int dir)
{
  if (dir > 0)        // forward
  {
    digitalWrite(a, HIGH);
    digitalWrite(b, LOW);
  }
  else if (dir < 0)   // backward
  {
    digitalWrite(a, LOW);
    digitalWrite(b, HIGH);
  }
  else                // stop
  {
    digitalWrite(a, LOW);
    digitalWrite(b, LOW);
  }
}

void setup()
{
  bt.begin(9600);

  pinMode(M1_A, OUTPUT); pinMode(M1_B, OUTPUT);
  pinMode(M2_A, OUTPUT); pinMode(M2_B, OUTPUT);
  // pinMode(M3_A, OUTPUT); pinMode(M3_B, OUTPUT);
  // pinMode(M4_A, OUTPUT); pinMode(M4_B, OUTPUT);

  digitalWrite(M1_A, LOW); digitalWrite(M1_B, LOW);
  digitalWrite(M2_A, LOW); digitalWrite(M2_B, LOW);
  // digitalWrite(M3_A, LOW); digitalWrite(M3_B, LOW);
  // digitalWrite(M4_A, LOW); digitalWrite(M4_B, LOW);
}

void loop()
{
  if (bt.available() >= sizeof(PacketData))
  {
    bt.readBytes((byte*)&data, sizeof(data));

    // ----- BUTTON SPIN -----
    bool btnB = data.buttons & (1 << 1); // Clockwise
    bool btnD = data.buttons & (1 << 3); // Counter-clockwise

    if (btnB) // 🔄 Clockwise
    {
      motor(M1_A, M1_B, -1);
      motor(M2_A, M2_B, -1);
      // motor(M3_A, M3_B,  1);
      // motor(M4_A, M4_B, -1);
      return;
    }

    if (btnD) // 🔄 Counter-clockwise
    {
      motor(M1_A, M1_B,  1);
      motor(M2_A, M2_B,  1);
      // motor(M3_A, M3_B, -1);
      // motor(M4_A, M4_B,  1);
      return;
    }

    // ----- JOYSTICK DIRECTION -----
    int x = data.x;
    int y = data.y;

    if (y > 140)       // forward
    {
      motor(M1_A, M1_B, -1);
      motor(M2_A, M2_B, 1);
      // motor(M3_A, M3_B, 1);
      // motor(M4_A, M4_B, 1);
    }
    else if (y < 110)  // backward
    {
      motor(M1_A, M1_B, 1);
      motor(M2_A, M2_B, -1);
      // motor(M3_A, M3_B, -1);
      // motor(M4_A, M4_B, -1);
    }
    else if (x > 140)  // right
    {
      motor(M1_A, M1_B, -1);
      motor(M2_A, M2_B, -1);
      // motor(M3_A, M3_B, -1);
      // motor(M4_A, M4_B, 1);
    }
    else if (x < 110)  // left
    {
      motor(M1_A, M1_B, 1);
      motor(M2_A, M2_B, 1);
      // motor(M3_A, M3_B, 1);
      // motor(M4_A, M4_B, -1);
    }
    else               // stop
    {
      motor(M1_A, M1_B, 0);
      motor(M2_A, M2_B, 0);
      // motor(M3_A, M3_B, 0);
      // motor(M4_A, M4_B, 0);
    }
  }
    // else{
    //   motor(M1_A, M1_B, 0);
    //   motor(M2_A, M2_B, 0);
    //   // motor(M3_A, M3_B, 0);
    //   // motor(M4_A, M4_B, 0);

    // }
}
