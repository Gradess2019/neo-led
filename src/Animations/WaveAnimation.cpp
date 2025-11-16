#include "NeoLED/Animations/WaveAnimation.h"
#include "NeoLED/NeoTypes.h"
#include <math.h>

WaveAnimation::WaveAnimation() : NeoAnimation(1.0f) {
    waveColor = 0x00FF00; // Default green
    waveLength = 3;
}

WaveAnimation::~WaveAnimation() {
    // Nothing to clean up
}

void WaveAnimation::begin() {
    NeoAnimation::begin();
}

void WaveAnimation::updateAnimation(NeoBuffer& outBuffer) {
    if (!this->isInitialized) return;

    // Calculate progress (0.0 to 1.0) within the animation length
    float progress = this->currentTime / this->length;

    // Clamp progress to [0, 1]
    if (progress < 0.0f) progress = 0.0f;
    if (progress > 1.0f) progress = 1.0f;

    int totalPixels = this->pixelCount;

    // Create virtual pixel count with padding on both sides
    int virtualPixelCount = totalPixels + waveLength * 2;

    // Calculate the wave position (can be fractional for smooth transitions)
    float wavePosition = progress * (virtualPixelCount - 1);

    // Extract RGB components from wave color
    uint8_t waveR = (waveColor >> 16) & 0xFF;
    uint8_t waveG = (waveColor >> 8) & 0xFF;
    uint8_t waveB = waveColor & 0xFF;

    // Process each pixel
    for (int i = 0; i < totalPixels; i++) {
        // Virtual position includes padding offset
        float virtualPixelPos = i + waveLength;

        // Calculate distance from wave center
        float distance = abs(virtualPixelPos - wavePosition);

        // Calculate brightness based on distance from wave center
        float brightness = 0.0f;

        // Calculate brightness with smooth falloff from center
        if (distance < waveLength) {
            // Smooth gradient from center outward
            float t = 1.0f - (distance / waveLength);

            // Apply ease-in-out curve (smoothstep)
            brightness = t * t * (3.0f - 2.0f * t);
        }

        // Apply brightness to color components
        uint8_t r = (uint8_t)(waveR * brightness);
        uint8_t g = (uint8_t)(waveG * brightness);
        uint8_t b = (uint8_t)(waveB * brightness);

        // Set pixel color
        uint32_t pixelColor = (r << 16) | (g << 8) | b;
        outBuffer.setPixel(i, pixelColor);
    }
}

void WaveAnimation::finish(NeoBuffer& outBuffer) {
    if (!this->isInitialized) return;
    
    // Clear all pixels
    for (uint16_t i = 0; i < this->pixelCount; i++) {
        outBuffer.setPixel(i, 0);
    }
}

void WaveAnimation::setData(JsonDocument& data) {
    // Call base class to parse control parameters (playRate, loop, reverse, blendMode)
    NeoAnimation::setData(data);
    
    // Parse JSON data for WaveAnimation
    if (data.containsKey(JsonKeys::Animation::Wave::COLOR)) {
        JsonObject colorObj = data[JsonKeys::Animation::Wave::COLOR];
        if (colorObj.containsKey(JsonKeys::Color::RED) &&
            colorObj.containsKey(JsonKeys::Color::GREEN) &&
            colorObj.containsKey(JsonKeys::Color::BLUE)) {
            uint8_t r = colorObj[JsonKeys::Color::RED];
            uint8_t g = colorObj[JsonKeys::Color::GREEN];
            uint8_t b = colorObj[JsonKeys::Color::BLUE];
            waveColor = (r << 16) | (g << 8) | b;
        }
    }

    if (data.containsKey(JsonKeys::Animation::Wave::LENGTH)) {
        waveLength = data[JsonKeys::Animation::Wave::LENGTH];
    }
}