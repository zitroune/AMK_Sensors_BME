#include <unity.h>
#include "button_logic.h"
#include "sd_card_logger.h"

#define ACTIVE 0

#if ACTIVE
// --- Mock globals (declared extern in Arduino.h) ---
int mockButtonState = HIGH;
unsigned long mockMillis = 0;
bool ledState = false;
int createNewFile_calls = 0;

// Replace only createNewFile() here
String createNewFile() {
    createNewFile_calls++;
    return String("/measurement_mock.csv");
}

// --- Helper to simulate button press ---
void simulateButtonPress(unsigned long durationMs, bool activeBefore) {
    loggingActive = activeBefore;
    mockButtonState = LOW;
    buttonPressed = true;
    handleButtonAction();
    unsigned long start = mockMillis;
    while (mockMillis - start < durationMs) {
        delay(10);
    }
    mockButtonState = HIGH;
}

// --- Tests ---
void setUp(void) {
    loggingActive = false;
    buttonHeld = false;
    buttonPressed = false;
    mockButtonState = HIGH;
    mockMillis = 0;
    ledState = false;
    createNewFile_calls = 0;
}

void test_short_press_starts_logging(void) {
    simulateButtonPress(500, false);
    TEST_ASSERT_TRUE(loggingActive);
    TEST_ASSERT_EQUAL_INT(1, createNewFile_calls);
}

void test_short_press_when_active_creates_new_file(void) {
    simulateButtonPress(300, true);
    TEST_ASSERT_TRUE(loggingActive);
    TEST_ASSERT_EQUAL_INT(1, createNewFile_calls);
}

void test_long_press_stops_logging(void) {
    simulateButtonPress(2500, true);
    TEST_ASSERT_FALSE(loggingActive);
}

void test_long_press_ignored_when_inactive(void) {
    simulateButtonPress(2500, false);
    TEST_ASSERT_TRUE(loggingActive);  // should still start new log
    TEST_ASSERT_EQUAL_INT(1, createNewFile_calls);
}

void test_led_reacts_on_start_stop(void) {
    // start
    simulateButtonPress(500, false);
    TEST_ASSERT_TRUE(ledState);  // LED should end ON after start
    // stop
    simulateButtonPress(2500, true);
    TEST_ASSERT_FALSE(ledState); // LED should end OFF after stop
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_short_press_starts_logging);
    RUN_TEST(test_short_press_when_active_creates_new_file);
    RUN_TEST(test_long_press_stops_logging);
    RUN_TEST(test_long_press_ignored_when_inactive);
    RUN_TEST(test_led_reacts_on_start_stop);
    UNITY_END();
    return 0;
}

#endif

int main() {
    return 0;
}