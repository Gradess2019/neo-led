#include "NeoLED/Animations/ColorTransitionAnimation.h"
#include "NeoLED/NeoTypes.h"

template<uint16_t MAX_PIXELS>
ColorTransitionAnimation<MAX_PIXELS>::ColorTransitionAnimation() 
    : NeoAnimation<MAX_PIXELS>(1.0f), startColor(0), endColor(0) {
}

template<uint16_t MAX_PIXELS>
ColorTransitionAnimation<MAX_PIXELS>::~ColorTransitionAnimation() {
    // Nothing to clean up
}

template<uint16_t MAX_PIXELS>
void ColorTransitionAnimation<MAX_PIXELS>::begin() {
    NeoAnimation<MAX_PIXELS>::begin();
}

template<uint16_t MAX_PIXELS>
void ColorTransitionAnimation<MAX_PIXELS>::updateAnimation(NeoBuffer<MAX_PIXELS>& outBuffer) {
    if (!this->isInitialized) return;

    // Calculate progress (0.0 to 1.0) within the animation length
    float progress = this->currentTime / this->length;
    
    // Clamp progress to [0, 1]
    if (progress < 0.0f) progress = 0.0f;
    if (progress > 1.0f) progress = 1.0f;

    // Extract RGB components from start color (Adafruit_NeoPixel format)
    uint8_t startR = (startColor >> 16) & 0xFF;
    uint8_t startG = (startColor >> 8) & 0xFF;
    uint8_t startB = startColor & 0xFF;

    // Extract RGB components from end color (Adafruit_NeoPixel format)
    uint8_t endR = (endColor >> 16) & 0xFF;
    uint8_t endG = (endColor >> 8) & 0xFF;
    uint8_t endB = endColor & 0xFF;
    
    // Interpolate between start and end colors
    uint8_t currentR = (uint8_t)(startR + (endR - startR) * progress);
    uint8_t currentG = (uint8_t)(startG + (endG - startG) * progress);
    uint8_t currentB = (uint8_t)(startB + (endB - startB) * progress);

    // Set all LEDs to the current color
    uint32_t currentColor = (currentR << 16) | (currentG << 8) | currentB;
    for (uint16_t i = 0; i < this->pixelCount; i++) {
        outBuffer.setPixel(i, currentColor);
    }
}

template<uint16_t MAX_PIXELS>
void ColorTransitionAnimation<MAX_PIXELS>::finish(NeoBuffer<MAX_PIXELS>& outBuffer) {
    // Ensure the final frame (end color) is applied
    for (uint16_t i = 0; i < this->pixelCount; i++) {
        outBuffer.setPixel(i, endColor);
    }
}

template<uint16_t MAX_PIXELS>
void ColorTransitionAnimation<MAX_PIXELS>::setData(JsonDocument& data) {
    // Parse JSON data for ColorTransitionAnimation
    if (data.containsKey(JsonKeys::Animation::ColorTransition::START_COLOR)) {
        JsonObject startColorObj = data[JsonKeys::Animation::ColorTransition::START_COLOR];
        if (startColorObj.containsKey(JsonKeys::Color::RED) && 
            startColorObj.containsKey(JsonKeys::Color::GREEN) && 
            startColorObj.containsKey(JsonKeys::Color::BLUE)) {
            uint8_t r = startColorObj[JsonKeys::Color::RED];
            uint8_t g = startColorObj[JsonKeys::Color::GREEN];
            uint8_t b = startColorObj[JsonKeys::Color::BLUE];
            startColor = (r << 16) | (g << 8) | b;
        }
    }
    
    if (data.containsKey(JsonKeys::Animation::ColorTransition::END_COLOR)) {
        JsonObject endColorObj = data[JsonKeys::Animation::ColorTransition::END_COLOR];
        if (endColorObj.containsKey(JsonKeys::Color::RED) && 
            endColorObj.containsKey(JsonKeys::Color::GREEN) && 
            endColorObj.containsKey(JsonKeys::Color::BLUE)) {
            uint8_t r = endColorObj[JsonKeys::Color::RED];
            uint8_t g = endColorObj[JsonKeys::Color::GREEN];
            uint8_t b = endColorObj[JsonKeys::Color::BLUE];
            endColor = (r << 16) | (g << 8) | b;
        }
    }
}