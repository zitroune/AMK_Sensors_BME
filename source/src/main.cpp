#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>
#include "mqtt_client.h"

#include "button_logic.h"

#define TEMPERATURESENSOR 200
#define BAUDRATE 115200
#define LOOP_INTERVALL 1000
const unsigned long MEASUREMENT_DURATION = 24UL * 60UL * 60UL * 1000UL;  // 24h in ms

Adafruit_BME680 bme;
unsigned long lastLog = 0;

void setup() {
  // run once:
  Serial.begin(BAUDRATE);
  delay(3000);

  setupButtonInterrupt();

  if (!bme.begin()){
    Serial.println("This is not valid sensor");
    while(1);
  }
  
  initMQTT();
  startLog();
  Serial.println("Press button to log new measurement, long press to stop logging.");
}

void loop() {
  // run repeatedly:

  mqttLoop();

  if (buttonPressed) {
    handleButtonAction();
  }

  // Guards
  //if (!loggingActive) return;
  if (millis() - lastLog <= LOOP_INTERVALL) return; // Replaces delay(1000);
  if (!bme.performReading()) return;

  lastLog = millis();

  // Read data
  float temperature = bme.temperature;
  float humidity = bme.humidity;
  float pressure = bme.pressure/100.0;
  float resistance = bme.gas_resistance/1000.0;

  // Serial output
  Serial.printf("%.2f,%.2f,%.2f,%.2f\n", temperature, humidity, pressure, resistance);

  // MQTT logging
  logToMQTT(temperature, humidity, pressure, resistance);
}
