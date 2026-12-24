#pragma once

#include <Arduino.h>

// Чистая вспомогательная логика OTA — вынесена из OtaUpdater/SettingsState,
// чтобы покрыть её unit-тестами на хосте (test/ota_utils).
namespace OtaUtils
{
    // Индекс селекта "Период проверки" -> интервал в секундах (0 - никогда)
    inline size_t indexToSeconds(const uint8_t index)
    {
        switch (index)
        {
        case 1:
            return 3600;  // Every hour
        case 2:
            return 21600; // Every 6 hours
        case 3:
            return 43200; // Every 12 hours
        case 4:
            return 86400; // Every 24 hours
        default:
            return 0;     // Never
        }
    }

    // Добавляет схему http://, если в URL она не указана
    inline String ensureHttpProtocol(const String &url)
    {
        if (url.length() == 0)
        {
            return url;
        }
        if (url.startsWith("http://") || url.startsWith("https://"))
        {
            return url;
        }
        return "http://" + url;
    }

    // Дописывает urlParams к URL: '?' если параметров ещё нет, иначе '&'
    inline String addUrlParams(const String &url, const String &params)
    {
        if (params.length() == 0)
        {
            return url;
        }
        String result = url;
        if (result.indexOf('?') == -1)
        {
            result += '?';
        }
        else
        {
            result += '&';
        }
        result += params;
        return result;
    }
}
