#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>

#define TEMPERATURESENSOR 200
#define BUTTONPIN 0

Adafruit_BME680 bme;
static bool lastButtonState = HIGH;
static int measurementCounter = 1;
static int timeSinceLastMeasurement = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  if (!bme.begin()){
    Serial.println("This is not valid sensor");
    while(1);
  }

  Serial.print("Start,1\n");
}

void loop() {
  // put your main code here, to run repeatedly:

  if (digitalRead(BUTTONPIN) == LOW) {
    // End of Previous measurement
    Serial.print("End,");
    Serial.print(measurementCounter);
    Serial.print(",");
    Serial.print((millis()-timeSinceLastMeasurement)/1000.0);
    timeSinceLastMeasurement = millis();
    Serial.print("\n");

    // Start of new measurement
    measurementCounter++;
    Serial.print("Start,");
    Serial.print(measurementCounter);
    Serial.print("\n");
  }

  if (bme.performReading()){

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

    Serial.print("\n"); 
  }
}
