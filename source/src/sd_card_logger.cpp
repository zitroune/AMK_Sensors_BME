#include "sd_card_logger.h"
#include <SPI.h>
#include <SD.h>

File dataFile;
String currentFileName;

bool initSD() {
    if (!SD.begin()) {
        Serial.println("SD init failed!");
        return false;
    }
    Serial.println("SD card ready.");
    return true;
}

// Creates a new file "measurement_XXX.csv"
String createNewFile() {
    int index = 1;
    char filename[32];

    // Search next number
    do {
        sprintf(filename, "/measurement_%03d.csv", index++);
    } while (SD.exists(filename) && index < 999);

    currentFileName = String(filename);
    dataFile = SD.open(currentFileName, FILE_WRITE);
    if (!dataFile) {
        Serial.println("Could not create new file!");
        return "";
    }

    dataFile.println("Temperature,Humidity,Pressure,Resistance,HeaterTemp");
    dataFile.flush();

    Serial.print("Logging to file: ");
    Serial.println(currentFileName);
    return currentFileName;
}

void logToSD(float t, float h, float p, float r, int heaterTemp) {
    if (!dataFile) return;
    dataFile.printf("%.2f,%.2f,%.2f,%.2f,%d\n", t, h, p, r, heaterTemp);
    // Maybe flush periodically for long time logging
    dataFile.flush();
}