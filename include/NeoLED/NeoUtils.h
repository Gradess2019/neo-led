#ifndef NEOUTILS_H
#define NEOUTILS_H

#include <Arduino.h>
#include "NeoLED/NeoTypes.h"

class NeoUtils {
public:
    /**
     * Parse a blend mode string to NeoBlendMode enum
     * @param str The string to parse ("additive", "multiply")
     * @param defaultMode The default mode to return if string is invalid
     * @return The parsed NeoBlendMode or defaultMode if invalid
     */
    static NeoBlendMode parseBlendMode(const char* str, NeoBlendMode defaultMode = NeoBlendMode::ADDITIVE);
    
    /**
     * Parse a blend mode string to NeoBlendMode enum (case-insensitive)
     * @param str The string to parse ("additive", "multiply")
     * @param defaultMode The default mode to return if string is invalid
     * @return The parsed NeoBlendMode or defaultMode if invalid
     */
    static NeoBlendMode parseBlendMode(const String& str, NeoBlendMode defaultMode = NeoBlendMode::ADDITIVE);

private:
    // Helper function for case-insensitive string comparison
    static bool strEqualsIgnoreCase(const char* str1, const char* str2);
};

#endif // NEOUTILS_H
