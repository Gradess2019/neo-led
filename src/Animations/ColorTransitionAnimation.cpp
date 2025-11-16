#include "NeoLED/Animations/ColorTransitionAnimation.h"
#include "NeoLED/NeoTypes.h"

ColorTransitionAnimation::ColorTransitionAnimation() : NeoAnimation(1.0f) {
    startColor = 0;
    endColor = 0;
}

ColorTransitionAnimation::~ColorTransitionAnimation() {
    // Nothing to clean up
}

void ColorTransitionAnimation::begin() {
    NeoAnimation::begin();
}

void ColorTransitionAnimation::updateAnimation(NeoBuffer& outBuffer) {
    if (!this->isInitialized) return;
    
    float progress = this->currentTime / this->length;
    
    // Clamp progress to [0, 1]
    if (progress < 0.0f) progress = 0.0f;
    if (progress > 1.0f) progress = 1.0f;
    
    // Extract RGB components from start and end colors
    uint8_t startR = (startColor >> 16) & 0xFF;
    uint8_t startG = (startColor >> 8) & 0xFF;
    uint8_t startB = startColor & 0xFF;
    
    uint8_t endR = (endColor >> 16) & 0xFF;
    uint8_t endG = (endColor >> 8) & 0xFF;
    uint8_t endB = endColor & 0xFF;
    
    // Interpolate between start and end colors
    uint8_t currentR = (uint8_t)(startR + (endR - startR) * progress);
    uint8_t currentG = (uint8_t)(startG + (endG - startG) * progress);
    uint8_t currentB = (uint8_t)(startB + (endB - startB) * progress);

    // Set all LEDs to the current color
    uint32_t currentColor = (currentR << 16) | (currentG << 8) | currentB;
    
    // Apply to all pixels
    for (uint16_t i = 0; i < this->pixelCount; i++) {
        outBuffer.setPixel(i, currentColor);
    }
}

void ColorTransitionAnimation::finish(NeoBuffer& outBuffer) {
    if (!this->isInitialized) return;
    
    // Set all pixels to the end color
    for (uint16_t i = 0; i < this->pixelCount; i++) {
        outBuffer.setPixel(i, endColor);
    }
}

void ColorTransitionAnimation::setData(JsonDocument& data) {
    // Call base class to parse control parameters (playRate, loop, reverse, blendMode)
    NeoAnimation::setData(data);
    
    // Extract start color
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
    
    // Extract end color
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