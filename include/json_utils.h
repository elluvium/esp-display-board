#ifndef JSON_UTILS_H
#define JSON_UTILS_H

#include <Arduino.h>

class JSONUtils {
public:
    static String unescapeString(const String& str);
    static String extractStringValue(const String& json, const String& key);
    static int extractIntValue(const String& json, const String& key);
    static bool hasKey(const String& json, const String& key);
};

#endif
