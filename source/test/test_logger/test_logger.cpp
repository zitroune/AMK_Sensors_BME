#include <unity.h>
#include "sd_card_logger.h"

// --- Mock Implementations ---
bool mockFileExists(int num) { return num < 3; }
bool mockFileExists_none(int num) { return false; }
bool mockFileExists_ten(int num) { return num <= 10; }
bool mockFileExists_all(int num) { return num < 1000; }

// --- Test Cases ---
void test_filename_increment(void) {
    int index = 1;
    char filename[32];
    do { sprintf(filename, "/measurement_%03d.csv", index++); }
    while (mockFileExists(index - 1) && index < 999);
    TEST_ASSERT_EQUAL_STRING("/measurement_003.csv", filename);
}

void test_filename_first_file(void) {
    int index = 1;
    char filename[32];
    do { sprintf(filename, "/measurement_%03d.csv", index++); }
    while (mockFileExists_none(index - 1) && index < 999);
    TEST_ASSERT_EQUAL_STRING("/measurement_001.csv", filename);
}

void test_filename_after_ten_files(void) {
    int index = 1;
    char filename[32];
    do { sprintf(filename, "/measurement_%03d.csv", index++); }
    while (mockFileExists_ten(index - 1) && index < 999);
    TEST_ASSERT_EQUAL_STRING("/measurement_011.csv", filename);
}

void test_filename_overflow_protection(void) {
    int index = 1;
    char filename[32];
    do { sprintf(filename, "/measurement_%03d.csv", index++); }
    while (mockFileExists_all(index - 1) && index < 999);
    TEST_ASSERT_LESS_OR_EQUAL_INT(999, index);
}

void test_filename_format(void) {
    char filename[32];
    sprintf(filename, "/measurement_%03d.csv", 7);
    TEST_ASSERT_EQUAL_STRING("/measurement_007.csv", filename);
    sprintf(filename, "/measurement_%03d.csv", 42);
    TEST_ASSERT_EQUAL_STRING("/measurement_042.csv", filename);
    sprintf(filename, "/measurement_%03d.csv", 999);
    TEST_ASSERT_EQUAL_STRING("/measurement_999.csv", filename);
}

// --- Entry Point ---
int main() {
    UNITY_BEGIN();
    RUN_TEST(test_filename_increment);
    RUN_TEST(test_filename_first_file);
    RUN_TEST(test_filename_after_ten_files);
    RUN_TEST(test_filename_overflow_protection);
    RUN_TEST(test_filename_format);
    UNITY_END();
    return 0;
}
