#include "NeoLED/NeoUtils.h"

NeoBlendMode NeoUtils::parseBlendMode(const char* str, NeoBlendMode defaultMode) {
    if (str == nullptr) {
        return defaultMode;
    }
    
    if (strEqualsIgnoreCase(str, BlendModeStrings::ADDITIVE)) {
        return NeoBlendMode::ADDITIVE;
    } else if (strEqualsIgnoreCase(str, BlendModeStrings::MULTIPLY)) {
        return NeoBlendMode::MULTIPLY;
    } else if (strEqualsIgnoreCase(str, BlendModeStrings::REPLACE)) {
        return NeoBlendMode::REPLACE;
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

AnimationType NeoUtils::parseAnimationType(int typeInt, AnimationType defaultType) {
    // Validate range: 0=None, 1=ColorTransitionAnimation, 2=Wave, 3=ColorFill, 4=Twinkle,
    // 5=SweepReveal, 6=TilesReveal, 7=SunriseReveal
    if (typeInt < static_cast<int>(AnimationType::None) || typeInt > static_cast<int>(AnimationType::SunriseReveal)) {
        return defaultType;
    }
    return static_cast<AnimationType>(typeInt);
}