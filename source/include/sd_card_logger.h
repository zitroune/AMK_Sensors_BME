#ifndef SD_CARD_LOGGER_H
#define SD_CARD_LOGGER_H

#include <Arduino.h>

bool initSD();
String createNewFile();
void logToSD(float temperature, float humidity, float pressure, float resistance, int heaterTemp);

#endif