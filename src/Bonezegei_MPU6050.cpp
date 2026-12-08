/*
  Bonezegei_MPU6050.cpp
  Implementation file for MPU6050 6-Axis Accelerometer and Gyroscope
*/

#include "Bonezegei_MPU6050.h"

Bonezegei_MPU6050::Bonezegei_MPU6050(uint8_t addr) {
  _address = addr;
  _accelScale = 16384.0; // Default scale for ±2g
  _gyroScale = 131.0;    // Default scale for ±250 °/s

  _rawAccelX = 0;
  _rawAccelY = 0;
  _rawAccelZ = 0;
  _rawTemp = 0;
  _rawGyroX = 0;
  _rawGyroY = 0;
  _rawGyroZ = 0;
}

bool Bonezegei_MPU6050::begin(TwoWire &wirePort) {
  _wire = &wirePort;
  _wire->begin();

  // Verify chip ID (WHO_AM_I register 0x75 returns 0x68 by default)
  uint8_t whoAmI = readRegister(MPU6050_REG_WHO_AM_I);
  if (whoAmI != 0x68) {
    return false;
  }

  // Wake up MPU6050 (clear sleep bit in PWR_MGMT_1)
  writeRegister(MPU6050_REG_PWR_MGMT_1, 0x00);
  delay(10);

  // Set sample rate divider (1kHz / (1 + 7) = 125Hz)
  writeRegister(MPU6050_REG_SMPLRT_DIV, 0x07);

  // Set Digital Low Pass Filter (DLPF ~44Hz)
  writeRegister(MPU6050_REG_CONFIG, 0x03);

  // Set default ranges (±2g and ±250 °/s)
  setAccelRange(MPU6050_ACCEL_RANGE_2G);
  setGyroRange(MPU6050_GYRO_RANGE_250DPS);

  return true;
}

void Bonezegei_MPU6050::setAccelRange(mpu6050_accel_range_t range) {
  switch (range) {
    case MPU6050_ACCEL_RANGE_2G:  _accelScale = 16384.0; break;
    case MPU6050_ACCEL_RANGE_4G:  _accelScale = 8192.0;  break;
    case MPU6050_ACCEL_RANGE_8G:  _accelScale = 4096.0;  break;
    case MPU6050_ACCEL_RANGE_16G: _accelScale = 2048.0;  break;
  }

  writeRegister(MPU6050_REG_ACCEL_CONFIG, range << 3);
}

void Bonezegei_MPU6050::setGyroRange(mpu6050_gyro_range_t range) {
  switch (range) {
    case MPU6050_GYRO_RANGE_250DPS:  _gyroScale = 131.0; break;
    case MPU6050_GYRO_RANGE_500DPS:  _gyroScale = 65.5;  break;
    case MPU6050_GYRO_RANGE_1000DPS: _gyroScale = 32.8;  break;
    case MPU6050_GYRO_RANGE_2000DPS: _gyroScale = 16.4;  break;
  }

  writeRegister(MPU6050_REG_GYRO_CONFIG, range << 3);
}

bool Bonezegei_MPU6050::read() {
  _wire->beginTransmission(_address);
  _wire->write(MPU6050_REG_ACCEL_XOUT_H);
  if (_wire->endTransmission(false) != 0) {
    return false;
  }

  // Burst read 14 bytes: Accel (6) + Temp (2) + Gyro (6)
  if (_wire->requestFrom(_address, (uint8_t)14) != 14) {
    return false;
  }

  _rawAccelX = (int16_t)(_wire->read() << 8 | _wire->read());
  _rawAccelY = (int16_t)(_wire->read() << 8 | _wire->read());
  _rawAccelZ = (int16_t)(_wire->read() << 8 | _wire->read());
  _rawTemp   = (int16_t)(_wire->read() << 8 | _wire->read());
  _rawGyroX  = (int16_t)(_wire->read() << 8 | _wire->read());
  _rawGyroY  = (int16_t)(_wire->read() << 8 | _wire->read());
  _rawGyroZ  = (int16_t)(_wire->read() << 8 | _wire->read());

  return true;
}

int16_t Bonezegei_MPU6050::getRawAccelX() { return _rawAccelX; }
int16_t Bonezegei_MPU6050::getRawAccelY() { return _rawAccelY; }
int16_t Bonezegei_MPU6050::getRawAccelZ() { return _rawAccelZ; }
int16_t Bonezegei_MPU6050::getRawTemp()   { return _rawTemp; }
int16_t Bonezegei_MPU6050::getRawGyroX()  { return _rawGyroX; }
int16_t Bonezegei_MPU6050::getRawGyroY()  { return _rawGyroY; }
int16_t Bonezegei_MPU6050::getRawGyroZ()  { return _rawGyroZ; }

float Bonezegei_MPU6050::getAccelX() { return _rawAccelX / _accelScale; }
float Bonezegei_MPU6050::getAccelY() { return _rawAccelY / _accelScale; }
float Bonezegei_MPU6050::getAccelZ() { return _rawAccelZ / _accelScale; }
float Bonezegei_MPU6050::getTemp()   { return (_rawTemp / 340.0) + 36.53; }
float Bonezegei_MPU6050::getGyroX()  { return _rawGyroX / _gyroScale; }
float Bonezegei_MPU6050::getGyroY()  { return _rawGyroY / _gyroScale; }
float Bonezegei_MPU6050::getGyroZ()  { return _rawGyroZ / _gyroScale; }

void Bonezegei_MPU6050::writeRegister(uint8_t reg, uint8_t val) {
  _wire->beginTransmission(_address);
  _wire->write(reg);
  _wire->write(val);
  _wire->endTransmission();
}

uint8_t Bonezegei_MPU6050::readRegister(uint8_t reg) {
  _wire->beginTransmission(_address);
  _wire->write(reg);
  _wire->endTransmission(false);
  _wire->requestFrom(_address, (uint8_t)1);
  return _wire->read();
}
