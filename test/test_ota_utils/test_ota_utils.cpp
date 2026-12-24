// Unit-тесты OtaUtils: интервалы проверки обновлений и сборка OTA-URL.
// Именно здесь раньше жил баг с формированием URL (404 при установке OTA).
#include <unity.h>

#include "util/OtaUtils.h"

void setUp() {}
void tearDown() {}

// --- indexToSeconds ---------------------------------------------------------

void test_index_to_seconds_never()
{
    TEST_ASSERT_EQUAL_UINT(0, OtaUtils::indexToSeconds(0));
}

void test_index_to_seconds_every_hour()
{
    TEST_ASSERT_EQUAL_UINT(3600, OtaUtils::indexToSeconds(1));
}

void test_index_to_seconds_every_6_hours()
{
    TEST_ASSERT_EQUAL_UINT(21600, OtaUtils::indexToSeconds(2));
}

void test_index_to_seconds_every_12_hours()
{
    TEST_ASSERT_EQUAL_UINT(43200, OtaUtils::indexToSeconds(3));
}

void test_index_to_seconds_every_24_hours()
{
    TEST_ASSERT_EQUAL_UINT(86400, OtaUtils::indexToSeconds(4));
}

void test_index_to_seconds_unknown_index()
{
    TEST_ASSERT_EQUAL_UINT(0, OtaUtils::indexToSeconds(5));
    TEST_ASSERT_EQUAL_UINT(0, OtaUtils::indexToSeconds(255));
}

// --- ensureHttpProtocol -----------------------------------------------------

void test_ensure_protocol_empty_url_unchanged()
{
    TEST_ASSERT_EQUAL_STRING("", OtaUtils::ensureHttpProtocol("").c_str());
}

void test_ensure_protocol_keeps_http()
{
    TEST_ASSERT_EQUAL_STRING("http://example.com/firmware.bin",
                             OtaUtils::ensureHttpProtocol("http://example.com/firmware.bin").c_str());
}

void test_ensure_protocol_keeps_https()
{
    TEST_ASSERT_EQUAL_STRING("https://example.com/firmware.bin",
                             OtaUtils::ensureHttpProtocol("https://example.com/firmware.bin").c_str());
}

void test_ensure_protocol_adds_http()
{
    TEST_ASSERT_EQUAL_STRING("http://example.com/firmware.bin",
                             OtaUtils::ensureHttpProtocol("example.com/firmware.bin").c_str());
}

// --- addUrlParams -----------------------------------------------------------

void test_add_params_empty_params_unchanged()
{
    TEST_ASSERT_EQUAL_STRING("http://example.com/firmware.bin",
                             OtaUtils::addUrlParams("http://example.com/firmware.bin", "").c_str());
}

void test_add_params_no_query_uses_question_mark()
{
    TEST_ASSERT_EQUAL_STRING("http://example.com/firmware.bin?platform=esp8266",
                             OtaUtils::addUrlParams("http://example.com/firmware.bin", "platform=esp8266").c_str());
}

void test_add_params_existing_query_uses_ampersand()
{
    TEST_ASSERT_EQUAL_STRING("http://example.com/firmware.bin?platform=esp8266&v=2",
                             OtaUtils::addUrlParams("http://example.com/firmware.bin?platform=esp8266", "v=2").c_str());
}

void test_add_params_chain()
{
    String url = OtaUtils::addUrlParams("http://example.com/fw.bin", "a=1");
    url = OtaUtils::addUrlParams(url, "b=2");
    url = OtaUtils::addUrlParams(url, "c=3");
    TEST_ASSERT_EQUAL_STRING("http://example.com/fw.bin?a=1&b=2&c=3", url.c_str());
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_index_to_seconds_never);
    RUN_TEST(test_index_to_seconds_every_hour);
    RUN_TEST(test_index_to_seconds_every_6_hours);
    RUN_TEST(test_index_to_seconds_every_12_hours);
    RUN_TEST(test_index_to_seconds_every_24_hours);
    RUN_TEST(test_index_to_seconds_unknown_index);
    RUN_TEST(test_ensure_protocol_empty_url_unchanged);
    RUN_TEST(test_ensure_protocol_keeps_http);
    RUN_TEST(test_ensure_protocol_keeps_https);
    RUN_TEST(test_ensure_protocol_adds_http);
    RUN_TEST(test_add_params_empty_params_unchanged);
    RUN_TEST(test_add_params_no_query_uses_question_mark);
    RUN_TEST(test_add_params_existing_query_uses_ampersand);
    RUN_TEST(test_add_params_chain);
    return UNITY_END();
}
