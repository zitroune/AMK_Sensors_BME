#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string>

#define HIGH 1
#define LOW  0
#define INPUT_PULLUP 2

extern int mockButtonState;
extern unsigned long mockMillis;

inline void pinMode(int, int) {}
inline void digitalWrite(int, int) {}
inline void delay(int ms) { mockMillis += ms; }
inline int digitalRead(int) { return mockButtonState; }

inline unsigned long millis() { return mockMillis; }

class String : public std::string {
public:
    using std::string::string;
};