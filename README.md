# MPU-6050 Arduino Example with 1602 LCD

Reads accelerometer, gyroscope, and temperature from the MPU-6050 sensor and displays the data on a 1602 LCD via I2C. Also outputs to Serial Monitor.

## Hardware

### MPU-6050 wiring

| MPU-6050 Pin | Arduino Pin |
|-------------|-------------|
| VCC         | 3.3V or 5V  |
| GND         | GND         |
| SDA         | A4 (Uno) / 21 (Mega) |
| SCL         | A5 (Uno) / 20 (Mega) |
| AD0         | GND (sets I2C address to 0x68) |

### 1602 LCD with I2C backpack wiring

| LCD Pin | Arduino Pin |
|---------|-------------|
| VCC     | 5V          |
| GND     | GND         |
| SDA     | A4 (Uno) / 21 (Mega) — shared with MPU-6050 |
| SCL     | A5 (Uno) / 20 (Mega) — shared with MPU-6050 |

> Both devices share the same I2C bus (SDA/SCL). No conflict — they have different addresses.

## LCD Display

The display rotates through 3 screens every 2 seconds:

```
Screen 1 — Accelerometer:
+----------------+
| Accel (g)      |
| X:0.01 Y:-0.02 |
+----------------+

Screen 2 — Gyroscope:
+----------------+
| Gyro (deg/s)   |
| X:0.1 Y:-0.1   |
+----------------+

Screen 3 — Temperature:
+----------------+
| Temperature:   |
| 26.45 C        |
+----------------+
```

## Required Library

Install **LiquidCrystal_I2C** via Arduino Library Manager:
1. Open Arduino IDE
2. **Sketch → Include Library → Manage Libraries**
3. Search: `LiquidCrystal I2C`
4. Install the one by **Frank de Brabander**

## LCD I2C Address

Default address is `0x27`. If the display stays blank after upload, change it to `0x3F` in the code:
```cpp
LiquidCrystal_I2C lcd(0x3F, 16, 2);
```

## Default sensor ranges

| Sensor        | Range     | Sensitivity     |
|---------------|-----------|-----------------|
| Accelerometer | +-2g      | 16384 LSB/g     |
| Gyroscope     | +-250 d/s | 131 LSB/deg/s   |

## Usage

1. Open `mpu6050_example/mpu6050_example.ino` in Arduino IDE
2. Install the LiquidCrystal_I2C library
3. Select your board and port
4. Upload
5. LCD will show sensor data. Serial Monitor at **115200 baud** also works.
