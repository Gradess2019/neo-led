#include "NeoLED/NeoUtils.h"

NeoBlendMode NeoUtils::parseBlendMode(const char* str, NeoBlendMode defaultMode) {
    if (str == nullptr) {
        return defaultMode;
    }
    
    if (strEqualsIgnoreCase(str, BlendModeStrings::ADDITIVE)) {
        return NeoBlendMode::ADDITIVE;
    } else if (strEqualsIgnoreCase(str, BlendModeStrings::MULTIPLY)) {
        return NeoBlendMode::MULTIPLY;
    }
    
    return defaultMode;
}

NeoBlendMode NeoUtils::parseBlendMode(const String& str, NeoBlendMode defaultMode) {
    return parseBlendMode(str.c_str(), defaultMode);
}

bool NeoUtils::strEqualsIgnoreCase(const char* str1, const char* str2) {
    if (str1 == nullptr || str2 == nullptr) {
        return str1 == str2;
    }
    
    while (*str1 && *str2) {
        if (tolower(*str1) != tolower(*str2)) {
            return false;
        }
        str1++;
        str2++;
    }
    
    return *str1 == *str2;
}
