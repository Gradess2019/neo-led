#include "NeoLED/Core/NeoSimpleColorCorrection.h"

NeoSimpleColorCorrection::NeoSimpleColorCorrection(uint8_t rCorrection, uint8_t gCorrection, uint8_t bCorrection)
    : rCorrection(rCorrection), gCorrection(gCorrection), bCorrection(bCorrection) {
    for (int i = 0; i < 256; i++) gamma[i] = (uint16_t)(powf(i / 255.0f, 2.6f) * 65535.0f + 0.5f);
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

uint32_t NeoSimpleColorCorrection::correctColor(uint32_t color, float level) {
    if (level >= 1.0f) return correctColor(color);
    const uint32_t factor = (uint32_t)(level * 65536.0f);
    const uint8_t corrections[3] = {bCorrection, gCorrection, rCorrection};
    uint32_t out = 0;
    for (int i = 0; i < 3; i++) {
        const uint8_t channel = (uint16_t)((color >> (8 * i)) & 0xFF) * corrections[i] / 255;
        const uint32_t power = (gamma[channel] * factor) >> 16;  // below 65536 * 65536
        out |= ((power + 128) / 257) << (8 * i);
    }
    return out;
}
