#include <Wire.h>

#define MPU_ADDR 0x68

int16_t AccX, AccY, AccZ;
int16_t GyroX, GyroY, GyroZ;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // Wake up MPU6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission(true);
}

void loop() {

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 14, true);

  AccX = Wire.read() << 8 | Wire.read();
  AccY = Wire.read() << 8 | Wire.read();
  AccZ = Wire.read() << 8 | Wire.read();

  Wire.read(); Wire.read(); // skip temperature

  GyroX = Wire.read() << 8 | Wire.read();
  GyroY = Wire.read() << 8 | Wire.read();
  GyroZ = Wire.read() << 8 | Wire.read();

  // Convert to real units
  float Ax = AccX / 16384.0;
  float Ay = AccY / 16384.0;
  float Az = AccZ / 16384.0;

  float Gx = GyroX / 131.0;
  float Gy = GyroY / 131.0;
  float Gz = GyroZ / 131.0;

  Serial.print("Acc (g): ");
  Serial.print(Ax); Serial.print(" , ");
  Serial.print(Ay); Serial.print(" , ");
  Serial.print(Az);

  Serial.print("    Gyro (deg/s): ");
  Serial.print(Gx); Serial.print(" , ");
  Serial.print(Gy); Serial.print(" , ");
  Serial.println(Gz);

  delay(300);
}