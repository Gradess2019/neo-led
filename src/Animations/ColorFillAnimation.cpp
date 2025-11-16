#include "NeoLED/Animations/ColorFillAnimation.h"
#include "NeoLED/NeoTypes.h"
#include <Arduino.h>

ColorFillAnimation::ColorFillAnimation() : NeoAnimation(FLT_MAX) {
    colorCount = 0;
    initializeDefaultPalette();
}

ColorFillAnimation::~ColorFillAnimation() {
    // Nothing to clean up
}

void ColorFillAnimation::begin() {
    NeoAnimation::begin();
}

void ColorFillAnimation::initializeDefaultPalette() {
    // Default palette colors:
    // #ff4949 (red: 255, 73, 73)
    // #f9f251 (yellow: 249, 242, 81)
    // #1af66c (green: 26, 246, 108)
    // #3644ff (blue: 54, 68, 255)
    // #cb3cfd (purple: 203, 60, 253)
    
    colors[0] = (255UL << 16) | (73UL << 8) | 73UL;   // #ff4949
    colors[1] = (249UL << 16) | (242UL << 8) | 81UL;  // #f9f251
    colors[2] = (26UL << 16) | (246UL << 8) | 108UL; // #1af66c
    colors[3] = (54UL << 16) | (68UL << 8) | 255UL;  // #3644ff
    colors[4] = (203UL << 16) | (60UL << 8) | 253UL; // #cb3cfd
    colorCount = DEFAULT_COLOR_COUNT;
}

uint32_t ColorFillAnimation::getPixelColor(uint16_t pixelIndex) const {
    if (colorCount == 0) return 0;
    
    // Use hash function to deterministically assign color to each pixel
    uint32_t hash = pixelIndex * 2654435761UL; // Simple hash multiplier
    uint8_t colorIndex = (hash >> 16) % colorCount;
    return colors[colorIndex];
}

void ColorFillAnimation::updateAnimation(NeoBuffer& outBuffer) {
    if (!this->isInitialized || colorCount == 0) return;
    
    // Fill each pixel with a deterministic "random" color from the array
    // Using a simple hash function based on pixel index to ensure consistent assignment
    for (uint16_t i = 0; i < this->pixelCount; i++) {
        outBuffer.setPixel(i, getPixelColor(i));
    }
}

void ColorFillAnimation::finish(NeoBuffer& outBuffer) {
    if (!this->isInitialized || colorCount == 0) return;
    
    // On finish, fill with random colors (same as updateAnimation)
    updateAnimation(outBuffer);
}

void ColorFillAnimation::setData(JsonDocument& data) {
    // Call base class to parse control parameters (playRate, loop, reverse, blendMode)
    NeoAnimation::setData(data);
    
    // Parse color array from JSON
    if (data.containsKey(JsonKeys::Animation::ColorFill::COLORS)) {
        JsonArray colorsArray = data[JsonKeys::Animation::ColorFill::COLORS];
        colorCount = 0;
        
        // Parse up to MAX_COLORS colors from the array
        for (JsonObject colorObj : colorsArray) {
            if (colorCount >= MAX_COLORS) break;
            
            if (colorObj.containsKey(JsonKeys::Color::RED) &&
                colorObj.containsKey(JsonKeys::Color::GREEN) &&
                colorObj.containsKey(JsonKeys::Color::BLUE)) {
                uint8_t r = colorObj[JsonKeys::Color::RED];
                uint8_t g = colorObj[JsonKeys::Color::GREEN];
                uint8_t b = colorObj[JsonKeys::Color::BLUE];
                colors[colorCount] = (r << 16) | (g << 8) | b;
                colorCount++;
            }
        }
        
        // If no valid colors were parsed, use default palette
        if (colorCount == 0) {
            initializeDefaultPalette();
        }
    } else {
        // No colors provided, use default palette
        initializeDefaultPalette();
    }
}

