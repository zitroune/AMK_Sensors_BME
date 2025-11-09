#pragma once
#include <Arduino.h>

bool initMQTT();
String startLog();
String stopLog();
void logToMQTT(float t, float h, float p, float r);

void mqttLoop();