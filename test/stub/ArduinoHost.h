// Минимальный host-стаб Arduino API, нужного тестируемому коду.
// Используется только нативными тестами (env:test): подхватывается через
// -Itest/stub, когда исходники делают #include <Arduino.h>.
// Сборка прошивки этот файл не видит.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <string.h>

// ---------------------------------------------------------------------------
// PROGMEM / F() на хосте: flash-строки — обычные указатели на char
// ---------------------------------------------------------------------------
#ifndef PROGMEM
#define PROGMEM
#endif
#ifndef PGM_P
#define PGM_P const char *
#endif
#ifndef PSTR
#define PSTR(s) (s)
#endif
#ifndef strcpy_P
#define strcpy_P(dst, src) strcpy((dst), (src))
#endif

class __FlashStringHelper;

#ifndef F
#define F(string_literal) (reinterpret_cast<const __FlashStringHelper *>(string_literal))
#endif

using byte = unsigned char;

// ---------------------------------------------------------------------------
// Минимальный Arduino String на хосте
// ---------------------------------------------------------------------------
class String
{
public:
    String() {}
    String(const char *s) : _s(s ? s : "") {}
    String(char c) : _s(1, c) {}
    String(const __FlashStringHelper *flash) : _s(reinterpret_cast<const char *>(flash)) {}
    String(int v) : _s(std::to_string(v)) {}
    String(unsigned int v) : _s(std::to_string(v)) {}
    String(long v) : _s(std::to_string(v)) {}
    String(unsigned long v) : _s(std::to_string(v)) {}

    unsigned int length() const { return _s.size(); }
    char charAt(unsigned int index) const { return _s[index]; }
    char operator[](unsigned int index) const { return _s[index]; }

    bool startsWith(const char *prefix) const { return _s.rfind(prefix, 0) == 0; }
    bool startsWith(const String &prefix) const { return startsWith(prefix._s.c_str()); }

    int indexOf(char ch) const
    {
        size_t pos = _s.find(ch);
        return pos == std::string::npos ? -1 : static_cast<int>(pos);
    }
    int indexOf(char ch, unsigned int fromIndex) const
    {
        if (fromIndex > _s.size())
        {
            return -1;
        }
        size_t pos = _s.find(ch, fromIndex);
        return pos == std::string::npos ? -1 : static_cast<int>(pos);
    }

    String &operator=(const char *s)
    {
        _s = s ? s : "";
        return *this;
    }
    String &operator+=(const char *s)
    {
        _s += s;
        return *this;
    }
    String &operator+=(char ch)
    {
        _s += ch;
        return *this;
    }
    String &operator+=(const String &other)
    {
        _s += other._s;
        return *this;
    }

    const char *c_str() const { return _s.c_str(); }

    friend bool operator==(const String &a, const String &b) { return a._s == b._s; }
    friend bool operator==(const String &a, const char *b) { return a._s == b; }
    friend bool operator==(const char *a, const String &b) { return b._s == a; }
    friend bool operator!=(const String &a, const String &b) { return a._s != b._s; }
    friend bool operator!=(const String &a, const char *b) { return a._s != b; }
    friend bool operator!=(const char *a, const String &b) { return b._s != a; }

    friend String operator+(const String &a, const String &b) { return String(a._s + b._s); }
    friend String operator+(const String &a, const char *b) { return String(a._s + b); }
    friend String operator+(const char *a, const String &b) { return String(std::string(a) + b._s); }

private:
    explicit String(std::string s) : _s(std::move(s)) {}

    std::string _s;
};
