#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>

#define TEMPERATURESENSOR 200

Adafruit_BME680 bme;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(3000);

  if (!bme.begin()){
    Serial.println("This is not valid sensor");
    while(1);
  }
  
}

void loop() {
  // put your main code here, to run repeatedly:

  if (bme.performReading()){
    bme.setGasHeater(TEMPERATURESENSOR,10000);

    
    float temperature = bme.temperature;
    float humidity = bme.humidity;
    float pressure = bme.pressure/100.0;
    float resistance = bme.gas_resistance/1000.0;

    Serial.print(temperature);

    Serial.print(",");
    Serial.print(humidity);

    Serial.print(",");
    Serial.print(pressure);

    Serial.print(",");
    Serial.print(resistance);

    Serial.print(",");
    Serial.print(TEMPERATURESENSOR);
    

    Serial.print("\n");
    
  }
  
  delay(1000);
}
