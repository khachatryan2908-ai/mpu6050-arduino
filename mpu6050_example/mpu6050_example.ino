#include <Wire.h>

// MPU-6050 I2C address
#define MPU6050_ADDR 0x68

// Register addresses
#define PWR_MGMT_1   0x6B
#define ACCEL_XOUT_H 0x3B
#define GYRO_XOUT_H  0x43

// Sensitivity scale factors (default ranges)
// Accelerometer: ±2g  → 16384 LSB/g
// Gyroscope:     ±250°/s → 131 LSB/°/s
#define ACCEL_SCALE  16384.0
#define GYRO_SCALE   131.0

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Wake up MPU-6050 (it starts in sleep mode)
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(PWR_MGMT_1);
  Wire.write(0x00); // Clear sleep bit
  Wire.endTransmission(true);

  delay(100);
  Serial.println("MPU-6050 initialized!");
  Serial.println("Ax(g)\tAy(g)\tAz(g)\tGx(°/s)\tGy(°/s)\tGz(°/s)\tTemp(°C)");
}

void loop() {
  int16_t ax_raw, ay_raw, az_raw;
  int16_t gx_raw, gy_raw, gz_raw;
  int16_t temp_raw;

  // Request 14 bytes starting from ACCEL_XOUT_H
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(ACCEL_XOUT_H);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050_ADDR, 14, true);

  ax_raw   = Wire.read() << 8 | Wire.read();
  ay_raw   = Wire.read() << 8 | Wire.read();
  az_raw   = Wire.read() << 8 | Wire.read();
  temp_raw = Wire.read() << 8 | Wire.read();
  gx_raw   = Wire.read() << 8 | Wire.read();
  gy_raw   = Wire.read() << 8 | Wire.read();
  gz_raw   = Wire.read() << 8 | Wire.read();

  // Convert to human-readable units
  float ax = ax_raw / ACCEL_SCALE;
  float ay = ay_raw / ACCEL_SCALE;
  float az = az_raw / ACCEL_SCALE;

  float gx = gx_raw / GYRO_SCALE;
  float gy = gy_raw / GYRO_SCALE;
  float gz = gz_raw / GYRO_SCALE;

  // Temperature formula from datasheet
  float temp = (temp_raw / 340.0) + 36.53;

  // Print to Serial Monitor
  Serial.print(ax, 2); Serial.print("\t");
  Serial.print(ay, 2); Serial.print("\t");
  Serial.print(az, 2); Serial.print("\t");
  Serial.print(gx, 2); Serial.print("\t");
  Serial.print(gy, 2); Serial.print("\t");
  Serial.print(gz, 2); Serial.print("\t");
  Serial.println(temp, 2);

  delay(500);
}
