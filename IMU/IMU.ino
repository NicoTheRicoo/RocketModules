#include "Wire.h"
#include <MPU6050_light.h>

MPU6050 mpu(Wire);                              

void setup() {
  Serial.begin(115200);                         //setting baud rate
  Wire.begin();
  
  byte status = mpu.begin();                    //checking for connection
  Serial.print(F("MPU6050 status: "));
  Serial.println(status);
  while(status!=0){ } // stop everything if could not connect to MPU6050
  
  //callibration
  Serial.println(F("Calculating offsets, do not move MPU6050"));
  delay(1000);
  mpu.calcOffsets(true,true); // gyro and accelero
  Serial.println("Done!\n");
  
  //csv printout labels
  Serial.println("t_ms,AccX,AccY,AccZ,GyroX,GyroY,GyroZ");
}

void loop() {
  mpu.update();
  Serial.print(millis());
      Serial.print(",");
    //printout for acceleration (multiple of the gravity [1g = 9.81 m/s²])
    Serial.print(mpu.getAccX());
        Serial.print(",");
      Serial.print(mpu.getAccY());
        Serial.print(",");
      Serial.print(mpu.getAccZ());
        Serial.print(",");
    //printout for gyro (deg/s)
    Serial.print(mpu.getGyroX());
        Serial.print(",");
    Serial.print(mpu.getGyroY());
        Serial.print(",");
    Serial.print(mpu.getGyroZ());
    Serial.println();
    delay(1000);
}
