#include "json_utils.h"

String JSONUtils::unescapeString(const String& str) {
    String result;
    result.reserve(str.length());

    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] == '\\' && i + 1 < str.length()) {
            switch (str[i + 1]) {
                case 'n': result += '\n'; i++; break;
                case 't': result += '\t'; i++; break;
                case 'r': result += '\r'; i++; break;
                case '\\': result += '\\'; i++; break;
                case '"': result += '"'; i++; break;
                default: result += str[i]; break;
            }
        } else {
            result += str[i];
        }
    }
    return result;
}

String JSONUtils::extractStringValue(const String& json, const String& key) {
    String searchKey = "\"" + key + "\"";
    int keyStart = json.indexOf(searchKey);

    if (keyStart == -1) return "";

    int valueStart = json.indexOf("\"", keyStart + searchKey.length()) + 1;
    if (valueStart <= 0) return "";

    int valueEnd = json.indexOf("\"", valueStart);
    if (valueEnd == -1) return "";

    return unescapeString(json.substring(valueStart, valueEnd));
}

int JSONUtils::extractIntValue(const String& json, const String& key) {
    String searchKey = "\"" + key + "\"";
    int keyStart = json.indexOf(searchKey);

    if (keyStart == -1) return -1;

    int valueStart = json.indexOf(":", keyStart) + 1;
    if (valueStart <= 0) return -1;

    int valueEnd = json.indexOf(",", valueStart);
    if (valueEnd == -1) {
        valueEnd = json.indexOf("}", valueStart);
    }
    if (valueEnd == -1) return -1;

    String valueStr = json.substring(valueStart, valueEnd);
    valueStr.trim();
    return valueStr.toInt();
}

bool JSONUtils::hasKey(const String& json, const String& key) {
    String searchKey = "\"" + key + "\"";
    return json.indexOf(searchKey) != -1;
}
