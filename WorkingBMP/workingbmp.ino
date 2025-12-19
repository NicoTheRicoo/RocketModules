#include <Wire.h>
#include <Adafruit_BMP280.h>

//declaring global sensor variable
Adafruit_BMP280 bmp;
float base_pressure = 1013.25;

void setup() {

  Serial.begin(115200);                               //setting baud rate 
  delay(2000);
  
  Wire.begin(21,22);                                  //setting sda and scl for bmp
  Serial.println("Serial OK");
  bool check = bmp.begin(0x76);                       //setting slave address to either 0x76 or 0x77
  if (check == false){
    Serial.println("BMP failed at 0x76");
  check = bmp.begin(0x77);
  }
  if (check == false){
  Serial.println("BMP failed at 0x77");
  return;
  }
 Serial.println("BMP succeeded");                     //bmp successfully connected
 
 // Default settings from datasheet 
  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,       // Operating Mode
                  Adafruit_BMP280::SAMPLING_X2,       // Temp. oversampling 
                  Adafruit_BMP280::SAMPLING_X16,      // Pressure oversampling 
                  Adafruit_BMP280::FILTER_X16,        // Filtering. 
                  Adafruit_BMP280::STANDBY_MS_500);   // Standby time. 

//setting the starting point pressure
base_pressure = bmp.readPressure() / 100.0;
 Serial.print("Relative pressure is ");                     
 Serial.println(base_pressure);

Serial.println("t_ms,temp_C,pres_hPa,relAlt_m");
}

void loop() {
  // put your main code here, to run repeatedly:
    Serial.print(millis());
      Serial.print(",");
    Serial.print(bmp.readTemperature());
        Serial.print(",");
    Serial.print(bmp.readPressure() / 100.0);
        Serial.print(",");
    Serial.print(bmp.readAltitude(base_pressure)); /* Adjusted to local forecast! */

    Serial.println();
    delay(2000);

}

