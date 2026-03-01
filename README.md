# MPU-6050 Arduino Example

A simple Arduino example for reading accelerometer, gyroscope, and temperature data from the MPU-6050 sensor over I2C.

## Hardware

| MPU-6050 Pin | Arduino Pin |
|-------------|-------------|
| VCC         | 3.3V or 5V  |
| GND         | GND         |
| SDA         | A4 (Uno) / 21 (Mega) |
| SCL         | A5 (Uno) / 20 (Mega) |
| AD0         | GND (sets I2C address to 0x68) |

## What it reads

- **Accelerometer** — X, Y, Z axes in g (gravity units)
- **Gyroscope** — X, Y, Z axes in degrees per second
- **Temperature** — onboard sensor in °C

## Default ranges

| Sensor        | Range     | Sensitivity     |
|---------------|-----------|-----------------|
| Accelerometer | ±2g       | 16384 LSB/g     |
| Gyroscope     | ±250 °/s  | 131 LSB/°/s     |

## Usage

1. Open `mpu6050_example/mpu6050_example.ino` in Arduino IDE
2. Select your board and port
3. Upload
4. Open Serial Monitor at **115200 baud**

## Output example

```
Ax(g)   Ay(g)   Az(g)   Gx(°/s) Gy(°/s) Gz(°/s) Temp(°C)
0.01    -0.02   1.00    0.12    -0.08   0.03    26.45
```

## No external libraries needed

This example uses only the built-in `Wire.h` library for I2C communication.
