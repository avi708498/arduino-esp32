// ============================================================
//  SUMO BOT TRANSMITTER (with 4 directional buttons)
//  Hardware: Arduino UNO/Nano + Joystick + 4 Buttons + HC-05
//
//  HC-05  : TX->pin11, RX->pin10 (SoftwareSerial)
//  Joystick: VRX->A0, VRY->A1, SW->D2
//
//  Buttons (active LOW, use INPUT_PULLUP):
//    BTN_FORWARD  -> D3
//    BTN_BACKWARD -> D4
//    BTN_LEFT     -> D5
//    BTN_RIGHT    -> D6
// ============================================================

#include <SoftwareSerial.h>

SoftwareSerial BTSerial(11, 10);

// Joystick
const int JOY_X  = A0;
const int JOY_Y  = A1;
const int JOY_SW = 2;   // joystick push = emergency stop

// 4 Directional buttons
const int BTN_FORWARD  = 3;
const int BTN_BACKWARD = 4;
const int BTN_LEFT     = 5;
const int BTN_RIGHT    = 6;

const int DEADZONE  = 30;
const int BTN_SPEED = 200;  // speed used when a button is pressed (0-255)

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);

  pinMode(JOY_SW,       INPUT_PULLUP);
  pinMode(BTN_FORWARD,  INPUT_PULLUP);
  pinMode(BTN_BACKWARD, INPUT_PULLUP);
  pinMode(BTN_LEFT,     INPUT_PULLUP);
  pinMode(BTN_RIGHT,    INPUT_PULLUP);

  Serial.println("Transmitter ready.");
}

void loop() {
  // --- Read joystick ---
  int x = map(analogRead(JOY_X), 0, 1023, -255, 255);
  int y = map(analogRead(JOY_Y), 0, 1023, -255, 255);
  if (abs(x) < DEADZONE) x = 0;
  if (abs(y) < DEADZONE) y = 0;

  // --- Read buttons (LOW = pressed because of INPUT_PULLUP) ---
  bool fwd  = digitalRead(BTN_FORWARD)  == LOW;
  bool bwd  = digitalRead(BTN_BACKWARD) == LOW;
  bool lft  = digitalRead(BTN_LEFT)     == LOW;
  bool rgt  = digitalRead(BTN_RIGHT)    == LOW;
  bool stop = digitalRead(JOY_SW)       == LOW;

  int leftSpeed  = 0;
  int rightSpeed = 0;

  // --- Priority 1: Emergency stop (joystick button) ---
  if (stop) {
    leftSpeed  = 0;
    rightSpeed = 0;
  }

  // --- Priority 2: Button D-pad control ---
  else if (fwd || bwd || lft || rgt) {

    if (fwd) {
      // Both motors forward
      leftSpeed  =  BTN_SPEED;
      rightSpeed =  BTN_SPEED;
    }
    else if (bwd) {
      // Both motors backward
      leftSpeed  = -BTN_SPEED;
      rightSpeed = -BTN_SPEED;
    }
    else if (lft) {
      // Spin left: left motor back, right motor forward
      leftSpeed  = -BTN_SPEED;
      rightSpeed =  BTN_SPEED;
    }
    else if (rgt) {
      // Spin right: left motor forward, right motor back
      leftSpeed  =  BTN_SPEED;
      rightSpeed = -BTN_SPEED;
    }

  }

  // --- Priority 3: Joystick (when no button is pressed) ---
  else {
    leftSpeed  = constrain(y + x, -255, 255);
    rightSpeed = constrain(y - x, -255, 255);
  }

  // --- Send packet "L<val>R<val>\n" ---
  String msg = "L" + String(leftSpeed) + "R" + String(rightSpeed) + "\n";
  BTSerial.print(msg);

  Serial.print("Sending -> ");
  Serial.print(msg);

  delay(50);
}
