
/*
  Bonezegei_MPU6050.h
  Arduino library for MPU6050 6-Axis Accelerometer and Gyroscope
*/

#ifndef BONEZEGEI_MPU6050_H
#define BONEZEGEI_MPU6050_H

#include <Arduino.h>
#include <Wire.h>

#define MPU6050_I2C_ADDR          0x68
#define MPU6050_I2C_ADDR_ALT      0x69

// Registers
#define MPU6050_REG_SMPLRT_DIV    0x19
#define MPU6050_REG_CONFIG        0x1A
#define MPU6050_REG_GYRO_CONFIG   0x1B
#define MPU6050_REG_ACCEL_CONFIG  0x1C
#define MPU6050_REG_ACCEL_XOUT_H  0x3B
#define MPU6050_REG_TEMP_OUT_H    0x41
#define MPU6050_REG_GYRO_XOUT_H   0x43
#define MPU6050_REG_PWR_MGMT_1    0x6B
#define MPU6050_REG_WHO_AM_I      0x75

// Accelerometer Full-Scale Ranges
typedef enum {
  MPU6050_ACCEL_RANGE_2G  = 0x00, // ±2g (Default)
  MPU6050_ACCEL_RANGE_4G  = 0x01, // ±4g
  MPU6050_ACCEL_RANGE_8G  = 0x02, // ±8g
  MPU6050_ACCEL_RANGE_16G = 0x03  // ±16g
} mpu6050_accel_range_t;

// Gyroscope Full-Scale Ranges
typedef enum {
  MPU6050_GYRO_RANGE_250DPS  = 0x00, // ±250 °/s (Default)
  MPU6050_GYRO_RANGE_500DPS  = 0x01, // ±500 °/s
  MPU6050_GYRO_RANGE_1000DPS = 0x02, // ±1000 °/s
  MPU6050_GYRO_RANGE_2000DPS = 0x03  // ±2000 °/s
} mpu6050_gyro_range_t;

class Bonezegei_MPU6050 {
public:
  Bonezegei_MPU6050(uint8_t addr = MPU6050_I2C_ADDR);

  bool begin(TwoWire &wirePort = Wire);
  bool read();

  // Raw Sensor Values
  int16_t getRawAccelX();
  int16_t getRawAccelY();
  int16_t getRawAccelZ();
  int16_t getRawTemp();
  int16_t getRawGyroX();
  int16_t getRawGyroY();
  int16_t getRawGyroZ();

  // Scaled Sensor Values (g, °C, °/s)
  float getAccelX();
  float getAccelY();
  float getAccelZ();
  float getTemp();
  float getGyroX();
  float getGyroY();
  float getGyroZ();

  // Configuration
  void setAccelRange(mpu6050_accel_range_t range);
  void setGyroRange(mpu6050_gyro_range_t range);

private:
  uint8_t _address;
  TwoWire *_wire;
  float _accelScale;
  float _gyroScale;

  int16_t _rawAccelX;
  int16_t _rawAccelY;
  int16_t _rawAccelZ;
  int16_t _rawTemp;
  int16_t _rawGyroX;
  int16_t _rawGyroY;
  int16_t _rawGyroZ;

  void writeRegister(uint8_t reg, uint8_t val);
  uint8_t readRegister(uint8_t reg);
};

#endif