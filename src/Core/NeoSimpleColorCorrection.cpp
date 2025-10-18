#include "NeoLED/Core/NeoSimpleColorCorrection.h"

NeoSimpleColorCorrection::NeoSimpleColorCorrection(uint8_t rCorrection, uint8_t gCorrection, uint8_t bCorrection)
    : rCorrection(rCorrection), gCorrection(gCorrection), bCorrection(bCorrection) {
}

uint32_t NeoSimpleColorCorrection::correctColor(uint32_t color) {
    uint8_t r = (color >> 16) & 0xFF;
    uint8_t g = (color >> 8) & 0xFF;
    uint8_t b = color & 0xFF;

    // Apply correction values
    r = (uint16_t)r * rCorrection / 255;
    g = (uint16_t)g * gCorrection / 255;
    b = (uint16_t)b * bCorrection / 255;
    
    // Apply gamma correction and return
    return Adafruit_NeoPixel::gamma32(Adafruit_NeoPixel::Color(r, g, b));
}
