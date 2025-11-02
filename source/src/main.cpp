#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>
#include "sd_card_logger.h"

#define TEMPERATURESENSOR 200
#define BUTTON_PIN 0     // Boot button on ESP32-S2 (TODO check board)
#define LED_PIN 13       // Onboard LED (TODO check board)
#define BLINK_LONG 200
#define BLINK_SHORT 100
#define LONG_PRESS_INTERVALL 2000
#define BAUDRATE 115200
#define LOOP_INTERVALL 1000

Adafruit_BME680 bme;
bool loggingActive = false;
volatile bool buttonPressed = false;  // ISR flag
unsigned long lastLog = 0;
unsigned long buttonPressTime = 0;
unsigned long buttonReleaseTime = 0;
bool buttonHeld = false;

unsigned long measurementStartTime = 0; // For logging > 24h
const unsigned long MEASUREMENT_DURATION = 24UL * 60UL * 60UL * 1000UL;  // 24h in ms

// Interrupt for button pressed instead of polling in loop
void IRAM_ATTR handleButtonPress() {
    static unsigned long lastInterruptTime = 0;
    unsigned long interruptTime = millis();

    // debounce check (ignore triggers <300ms apart)
    if (interruptTime - lastInterruptTime > 300) {
        buttonPressed = true;
    }
    lastInterruptTime = interruptTime;
}

// LED control
void indicateSystemStart() {
    for (int i = 0; i < 5; i++) {   // blink 5 times to signal system start
        digitalWrite(LED_PIN, LOW);
        delay(BLINK_SHORT);
        digitalWrite(LED_PIN, HIGH);
        delay(BLINK_SHORT);
    }
    digitalWrite(LED_PIN, LOW);     // LED off, no active logging
}



void indicateLoggingStart() {
    digitalWrite(LED_PIN, HIGH);    // LED on
    delay(BLINK_LONG);
    digitalWrite(LED_PIN, LOW);     // Blink once to confirm
    delay(BLINK_SHORT);
    digitalWrite(LED_PIN, HIGH);    // LED on for ongoing logging
}

void indicateLoggingStop() {
    for (int i = 0; i < 3; i++) {   // blink 3 times to signal stop
        digitalWrite(LED_PIN, LOW);
        delay(BLINK_SHORT);
        digitalWrite(LED_PIN, HIGH);
        delay(BLINK_SHORT);
    }
    digitalWrite(LED_PIN, LOW);     // LED off, no active logging
}

// Button logic
void handleButtonAction() {
    buttonPressed = false;
    buttonPressTime = millis();

    while (digitalRead(BUTTON_PIN) == LOW) {
        delay(10); // wait until released
        if (millis() - buttonPressTime > LONG_PRESS_INTERVALL && loggingActive) { // long press = stop
            loggingActive = false;
            Serial.println("Logging stopped (long press)");
            indicateLoggingStop();
            buttonHeld = true;
            break;
        }
    }

    if (!buttonHeld) {
        createNewFile();
        loggingActive = true;
        measurementStartTime = millis(); // for logging > 24h
        Serial.println("New measurement started");
        indicateLoggingStart();
    }

    buttonHeld = false;
}


void setup() {
  // run once:
  Serial.begin(BAUDRATE);
  delay(3000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), handleButtonPress, FALLING);

  if (!bme.begin()){
    Serial.println("This is not valid sensor");
    while(1);
  }

  bme.setGasHeater(TEMPERATURESENSOR, 10000); // Set only once

  initSD();
  Serial.println("Press button to log new measurement, long press to stop logging.");
}

void loop() {
  // run repeatedly:

  // Handle button press event
  if (buttonPressed) {
    handleButtonAction();
  }

  // Guards
  if (!loggingActive) return;
  if (millis() - lastLog <= LOOP_INTERVALL) return; // Replaces delay(1000);
  if (!bme.performReading()) return;

  // check for 24-hour rollover
  if (millis() - measurementStartTime >= MEASUREMENT_DURATION) {
    Serial.println("24h reached — creating new file");
    createNewFile();
    measurementStartTime = millis();  // Reset starttime
  }

  lastLog = millis();

  //bme.setGasHeater(TEMPERATURESENSOR,10000);  // TODO Check how that works

  // Read data
  float temperature = bme.temperature;
  float humidity = bme.humidity;
  float pressure = bme.pressure/100.0;
  float resistance = bme.gas_resistance/1000.0;

  // Serial output
  Serial.printf("%.2f,%.2f,%.2f,%.2f,%d\n",
                temperature, humidity, pressure, resistance, TEMPERATURESENSOR);

  // SD card logging
  logToSD(temperature, humidity, pressure, resistance, TEMPERATURESENSOR);
}
