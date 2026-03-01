#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// MPU-6050 I2C address
#define MPU6050_ADDR 0x68

// Register addresses
#define PWR_MGMT_1   0x6B
#define ACCEL_XOUT_H 0x3B

// Sensitivity scale factors (default ranges)
// Accelerometer: +-2g     -> 16384 LSB/g
// Gyroscope:     +-250/s  -> 131 LSB/deg/s
#define ACCEL_SCALE  16384.0
#define GYRO_SCALE   131.0

// LCD I2C address: 0x27 is most common, try 0x3F if display stays blank
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Screen rotation: 0 = Accelerometer, 1 = Gyroscope, 2 = Temperature
uint8_t screen = 0;
unsigned long lastSwitch = 0;
#define SCREEN_INTERVAL 2000  // ms between screen switches

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Wake up MPU-6050 (it starts in sleep mode)
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(PWR_MGMT_1);
  Wire.write(0x00);
  Wire.endTransmission(true);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("  MPU-6050 Ready");
  lcd.setCursor(0, 1);
  lcd.print("  Initializing..");
  delay(1500);
  lcd.clear();

  Serial.println("MPU-6050 + LCD initialized!");
  Serial.println("Ax(g)\tAy(g)\tAz(g)\tGx(d/s)\tGy(d/s)\tGz(d/s)\tTemp(C)");
}

void loop() {
  int16_t ax_raw, ay_raw, az_raw;
  int16_t gx_raw, gy_raw, gz_raw;
  int16_t temp_raw;

  // Read 14 bytes from MPU-6050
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

  float temp = (temp_raw / 340.0) + 36.53;

  // Print to Serial Monitor
  Serial.print(ax, 2); Serial.print("\t");
  Serial.print(ay, 2); Serial.print("\t");
  Serial.print(az, 2); Serial.print("\t");
  Serial.print(gx, 2); Serial.print("\t");
  Serial.print(gy, 2); Serial.print("\t");
  Serial.print(gz, 2); Serial.print("\t");
  Serial.println(temp, 2);

  // Switch screen every SCREEN_INTERVAL ms
  if (millis() - lastSwitch >= SCREEN_INTERVAL) {
    screen = (screen + 1) % 3;
    lastSwitch = millis();
    lcd.clear();
  }

  // Update LCD based on current screen
  switch (screen) {

    case 0:  // Accelerometer
      lcd.setCursor(0, 0);
      lcd.print("Accel (g)       ");
      lcd.setCursor(0, 1);
      lcd.print("X:");
      lcd.print(ax, 2);
      lcd.print(" Y:");
      lcd.print(ay, 2);
      break;

    case 1:  // Gyroscope
      lcd.setCursor(0, 0);
      lcd.print("Gyro (deg/s)    ");
      lcd.setCursor(0, 1);
      lcd.print("X:");
      lcd.print(gx, 1);
      lcd.print(" Y:");
      lcd.print(gy, 1);
      break;

    case 2:  // Temperature
      lcd.setCursor(0, 0);
      lcd.print("Temperature:    ");
      lcd.setCursor(0, 1);
      lcd.print(temp, 2);
      lcd.print(" C          ");
      break;
  }

  delay(200);
}
