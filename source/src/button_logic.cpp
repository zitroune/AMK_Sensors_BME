#include "button_logic.h"

bool loggingActive = false;
bool buttonHeld = false;
volatile bool buttonPressed = false;
unsigned long buttonPressTime = 0;
unsigned long measurementStartTime = 0;

// ------------------- INTERRUPT HANDLER -------------------
void IRAM_ATTR handleButtonPressISR() {
    static unsigned long lastInterruptTime = 0;
    unsigned long interruptTime = millis();

    // debounce check (ignore triggers <300ms apart)
    if (interruptTime - lastInterruptTime > 300) {
        buttonPressed = true;
    }
    lastInterruptTime = interruptTime;
}

// ------------------- LED FEEDBACK -------------------
void indicateSystemStart() {
    pinMode(LED_PIN, OUTPUT);
    for (int i = 0; i < 5; i++) {
        digitalWrite(LED_PIN, LOW);
        delay(BLINK_SHORT);
        digitalWrite(LED_PIN, HIGH);
        delay(BLINK_SHORT);
    }
    digitalWrite(LED_PIN, LOW);
}

void indicateLoggingStart() {
    digitalWrite(LED_PIN, HIGH);
    delay(BLINK_LONG);
    digitalWrite(LED_PIN, LOW);
    delay(BLINK_SHORT);
    digitalWrite(LED_PIN, HIGH);
}

void indicateLoggingStop() {
    for (int i = 0; i < 3; i++) {
        digitalWrite(LED_PIN, LOW);
        delay(BLINK_SHORT);
        digitalWrite(LED_PIN, HIGH);
        delay(BLINK_SHORT);
    }
    digitalWrite(LED_PIN, LOW);
}

// ------------------- MAIN BUTTON LOGIC -------------------
void handleButtonAction() {
    buttonPressed = false;
    buttonPressTime = millis();

    while (digitalRead(BUTTON_PIN) == LOW) {
        delay(10);
        if (millis() - buttonPressTime > LONG_PRESS_INTERVAL && loggingActive) {
            loggingActive = false;
            Serial.println("Logging stopped (long press)");
            indicateLoggingStop();
            stopLog();
            buttonHeld = true;
            break;
        }
    }

    if (!buttonHeld) {
        //createNewFile();
        startLog();
        loggingActive = true;
        measurementStartTime = millis();
        Serial.println("New measurement started");
        indicateLoggingStart();
    }

    buttonHeld = false;
}

// ------------------- INITIAL SETUP -------------------
void setupButtonInterrupt() {
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), handleButtonPressISR, FALLING);
    indicateSystemStart();
}
