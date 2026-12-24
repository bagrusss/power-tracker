// Unit-тесты StrUtils: чтение PROGMEM-строк во внутренний буфер.
#include <unity.h>

#include "util/StrUtils.h"

void setUp() {}
void tearDown() {}

void test_read_flash_string()
{
    const char *result = StrUtils::read(F("hello"));
    TEST_ASSERT_EQUAL_STRING("hello", result);
}

void test_read_reuses_buffer()
{
    StrUtils::read(F("first"));
    const char *result = StrUtils::read(F("second"));
    TEST_ASSERT_EQUAL_STRING("second", result);
}

void test_read_empty_string()
{
    const char *result = StrUtils::read(F(""));
    TEST_ASSERT_EQUAL_STRING("", result);
}

void test_read_max_length_fits_buffer()
{
    // 31 символ + '\0' — ровно вместимость буфера
    const char *result = StrUtils::read(F("abcdefghijklmnopqrstuvwxyz01234"));
    TEST_ASSERT_EQUAL_STRING("abcdefghijklmnopqrstuvwxyz01234", result);
}

void test_read_str_returns_same_content()
{
    String result = StrUtils::readStr(F("title"));
    TEST_ASSERT_EQUAL_STRING("title", result.c_str());
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_read_flash_string);
    RUN_TEST(test_read_reuses_buffer);
    RUN_TEST(test_read_empty_string);
    RUN_TEST(test_read_max_length_fits_buffer);
    RUN_TEST(test_read_str_returns_same_content);
    return UNITY_END();
}
