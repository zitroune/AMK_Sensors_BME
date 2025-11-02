#pragma once
#include <Arduino.h>
#include "sd_card_logger.h"

// ----- CONFIGURATION -----
#define BUTTON_PIN 0     // Boot button (check board)
#define LED_PIN 13       // Onboard LED (check board)
#define BLINK_LONG 200
#define BLINK_SHORT 100
#define LONG_PRESS_INTERVAL 2000  // in ms

// ----- STATE VARIABLES -----
extern bool loggingActive;
extern bool buttonHeld;
extern volatile bool buttonPressed;
extern unsigned long buttonPressTime;
extern unsigned long measurementStartTime;

// ----- FUNCTIONS -----
void handleButtonAction();
void indicateSystemStart();
void indicateLoggingStart();
void indicateLoggingStop();
void setupButtonInterrupt();
