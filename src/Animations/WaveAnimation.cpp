#include "Animations/WaveAnimation.h"
#include "NeoTypes.h"
#include <cmath>

WaveAnimation::WaveAnimation()
    : BaseAnimation(1.0f), waveColor(Adafruit_NeoPixel::Color(255, 255, 255)), waveLength(1) {
    // Default length is 1.0f (1 second) from BaseAnimation
    // Default color is white, wave length is 1 pixel
}

WaveAnimation::~WaveAnimation() {
    // Nothing to clean up
}

void WaveAnimation::begin() {
    BaseAnimation::begin(); // Call base class begin
}

void WaveAnimation::update(Adafruit_NeoPixel& strip, float currentTime) {
    if (!isInitialized) return;

    // Calculate progress (0.0 to 1.0) within the animation length
    float progress = fmod(currentTime, getLength()) / getLength();

    // Clamp progress to [0, 1]
    if (progress < 0.0f) progress = 0.0f;
    if (progress > 1.0f) progress = 1.0f;

    // Clear all pixels first
    strip.clear();

    int totalPixels = strip.numPixels();
    
    // Calculate which pixel should be lit based on progress
    int currentPixel = (int)(progress * (totalPixels + waveLength));
    
    // Light up the wave - only the last 'waveLength' pixels should be lit
    for (int i = 0; i < waveLength; i++) {
        int pixelIndex = currentPixel - i;
        if (pixelIndex >= 0 && pixelIndex < totalPixels) {
            strip.setPixelColor(pixelIndex, waveColor);
        }
    }
}

void WaveAnimation::finish(Adafruit_NeoPixel& strip) {
    // Wave has passed - clear all pixels
    strip.clear();
}

void WaveAnimation::setData(JsonDocument& data) {
    // Parse JSON data for WaveAnimation
    if (data.containsKey(JsonKeys::Animation::Wave::COLOR)) {
        JsonObject colorObj = data[JsonKeys::Animation::Wave::COLOR];
        if (colorObj.containsKey(JsonKeys::Color::RED) && 
            colorObj.containsKey(JsonKeys::Color::GREEN) && 
            colorObj.containsKey(JsonKeys::Color::BLUE)) {
            uint8_t r = colorObj[JsonKeys::Color::RED];
            uint8_t g = colorObj[JsonKeys::Color::GREEN];
            uint8_t b = colorObj[JsonKeys::Color::BLUE];
            waveColor = Adafruit_NeoPixel::Color(r, g, b);
        }
    }
    
    if (data.containsKey(JsonKeys::Animation::Wave::LENGTH)) {
        waveLength = data[JsonKeys::Animation::Wave::LENGTH];
    }
}
