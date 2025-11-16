#include "NeoLED/Animations/TwinkleAnimation.h"
#include "NeoLED/NeoTypes.h"
#include <Arduino.h>
#include <cmath>

TwinkleAnimation::TwinkleAnimation() : ColorFillAnimation() {
    minInterval = DEFAULT_MIN_INTERVAL;
    maxInterval = DEFAULT_MAX_INTERVAL;
}

TwinkleAnimation::~TwinkleAnimation() {
    // Nothing to clean up
}

void TwinkleAnimation::begin() {
    ColorFillAnimation::begin();
}

float TwinkleAnimation::getPixelInterval(uint16_t pixelIndex) {
    // Use hash function to deterministically assign interval to each pixel
    uint32_t hash = pixelIndex * 1103515245UL; // Different multiplier for interval
    float normalized = ((hash >> 16) & 0xFFFF) / 65535.0f; // 0.0 to 1.0
    return minInterval + (maxInterval - minInterval) * normalized;
}

float TwinkleAnimation::getPixelPhaseOffset(uint16_t pixelIndex) {
    // Use hash function to deterministically assign phase offset to each pixel
    // This spreads out when pixels start their cycles
    uint32_t hash = pixelIndex * 1664525UL; // Different multiplier for phase
    float normalized = ((hash >> 16) & 0xFFFF) / 65535.0f; // 0.0 to 1.0
    return normalized * maxInterval; // Offset up to maxInterval
}

float TwinkleAnimation::computeFadeAlpha(uint16_t pixelIndex, float currentTime) {
    float interval = getPixelInterval(pixelIndex);
    float phaseOffset = getPixelPhaseOffset(pixelIndex);
    
    // Calculate time within the pixel's cycle (accounting for phase offset)
    // Each cycle is one interval: fade in (50%) then fade out (50%)
    float cycleTime = fmodf(currentTime + phaseOffset, interval);
    float halfInterval = interval * 0.5f;
    
    // Fade in for first half, fade out for second half
    if (cycleTime < halfInterval) {
        // Fade in: 0.0 to 1.0 over halfInterval duration
        return cycleTime / halfInterval;
    } else {
        // Fade out: 1.0 to 0.0 over halfInterval duration
        float fadeOutTime = cycleTime - halfInterval;
        return 1.0f - (fadeOutTime / halfInterval);
    }
}

void TwinkleAnimation::updateAnimation(NeoBuffer& outBuffer) {
    if (!this->isInitialized || colorCount == 0) return;
    
    // Update each pixel with fade-in/fade-out effect
    for (uint16_t i = 0; i < this->pixelCount; i++) {
        uint32_t baseColor = getPixelColor(i);
        float alpha = computeFadeAlpha(i, this->currentTime);
        
        // Clamp alpha to [0, 1]
        if (alpha < 0.0f) alpha = 0.0f;
        if (alpha > 1.0f) alpha = 1.0f;
        
        // Extract RGB components
        uint8_t r = (baseColor >> 16) & 0xFF;
        uint8_t g = (baseColor >> 8) & 0xFF;
        uint8_t b = baseColor & 0xFF;
        
        // Apply alpha (fade)
        uint8_t fadedR = (uint8_t)(r * alpha);
        uint8_t fadedG = (uint8_t)(g * alpha);
        uint8_t fadedB = (uint8_t)(b * alpha);
        
        // Combine back into color
        uint32_t fadedColor = (fadedR << 16) | (fadedG << 8) | fadedB;
        outBuffer.setPixel(i, fadedColor);
    }
}

void TwinkleAnimation::finish(NeoBuffer& outBuffer) {
    if (!this->isInitialized || colorCount == 0) return;
    
    // On finish, set all pixels to black (faded out)
    for (uint16_t i = 0; i < this->pixelCount; i++) {
        outBuffer.setPixel(i, 0);
    }
}

void TwinkleAnimation::setData(JsonDocument& data) {
    // Call base class to parse control parameters (playRate, loop, reverse, blendMode)
    NeoAnimation::setData(data);
    
    // Parse color array from JSON (using Twinkle::COLORS key, but same structure as ColorFill)
    if (data.containsKey(JsonKeys::Animation::Twinkle::COLORS)) {
        JsonArray colorsArray = data[JsonKeys::Animation::Twinkle::COLORS];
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
    
    // Parse interval range from JSON
    if (data.containsKey(JsonKeys::Animation::Twinkle::MIN_INTERVAL)) {
        minInterval = data[JsonKeys::Animation::Twinkle::MIN_INTERVAL].as<float>();
        if (minInterval < 0.1f) minInterval = 0.1f; // Minimum 0.1 seconds
    }
    
    if (data.containsKey(JsonKeys::Animation::Twinkle::MAX_INTERVAL)) {
        maxInterval = data[JsonKeys::Animation::Twinkle::MAX_INTERVAL].as<float>();
        if (maxInterval < minInterval) maxInterval = minInterval; // Ensure max >= min
    }
}

