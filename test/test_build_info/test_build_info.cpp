// Unit-тесты BuildInfo: формат полной версии и усечение по размеру буфера.
#include <unity.h>

#include "util/BuildInfo.h"

void setUp() {}
void tearDown() {}

void test_getters_match_macros()
{
    TEST_ASSERT_EQUAL_STRING(BUILD_VERSION, BuildInfo::getVersion());
    TEST_ASSERT_EQUAL_STRING(BUILD_PLATFORM, BuildInfo::getPlatform());
    TEST_ASSERT_EQUAL_STRING(BUILD_TYPE, BuildInfo::getBuildType());
    TEST_ASSERT_EQUAL_INT(BUILD_NUMBER, BuildInfo::getBuildNumber());
}

void test_full_version_format()
{
    // Формат: version_platform_type_number — три разделителя
    char buf[64];
    BuildInfo::getFullVersion(buf, sizeof(buf));

    int separators = 0;
    for (const char *p = buf; *p; ++p)
    {
        if (*p == '_')
        {
            ++separators;
        }
    }
    TEST_ASSERT_EQUAL_INT(3, separators);
    TEST_ASSERT_EQUAL_STRING(BUILD_VERSION "_" BUILD_PLATFORM "_" BUILD_TYPE, [&]
    {
        // отрезаем последний сегмент (номер сборки)
        static char prefix[64];
        strncpy(prefix, buf, sizeof(prefix) - 1);
        prefix[sizeof(prefix) - 1] = '\0';
        char *last = strrchr(prefix, '_');
        if (last)
        {
            *last = '\0';
        }
        return prefix;
    }());
}

void test_full_version_truncates_safely()
{
    char buf[8];
    buf[0] = 'x';
    BuildInfo::getFullVersion(buf, 1);
    // размер 1: буфер обязан стать пустой строкой
    TEST_ASSERT_EQUAL_CHAR('\0', buf[0]);

    BuildInfo::getFullVersion(buf, sizeof(buf));
    // в любом случае строка завершена нулём
    TEST_ASSERT_EQUAL_CHAR('\0', buf[sizeof(buf) - 1]);
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_getters_match_macros);
    RUN_TEST(test_full_version_format);
    RUN_TEST(test_full_version_truncates_safely);
    return UNITY_END();
}
