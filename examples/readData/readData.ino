#include <Wire.h>
#include <Bonezegei_MPU6050.h>

Bonezegei_MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  while (!Serial);

  Serial.println("Initializing MPU6050...");

  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 sensor! Check wiring.");
    while (1);
  }

  // Optional: Customize ranges
  // mpu.setAccelRange(MPU6050_ACCEL_RANGE_4G);
  // mpu.setGyroRange(MPU6050_GYRO_RANGE_500DPS);

  Serial.println("MPU6050 Connected Successfully!");
}

void loop() {
  if (mpu.read()) {
    Serial.print("Accel (g)  -> X: "); Serial.print(mpu.getAccelX());
    Serial.print(" | Y: "); Serial.print(mpu.getAccelY());
    Serial.print(" | Z: "); Serial.println(mpu.getAccelZ());

    Serial.print("Gyro (°/s) -> X: "); Serial.print(mpu.getGyroX());
    Serial.print(" | Y: "); Serial.print(mpu.getGyroY());
    Serial.print(" | Z: "); Serial.println(mpu.getGyroZ());

    Serial.print("Temp (°C)  -> "); Serial.println(mpu.getTemp());
    Serial.println("---------------------------------");
  }

  delay(500);
}