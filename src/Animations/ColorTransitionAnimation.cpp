#include "ColorTransitionAnimation.h"
#include "NeoTypes.h"

ColorTransitionAnimation::ColorTransitionAnimation() 
    : BaseAnimation(1.0f), startColor(0), endColor(0) {
}

ColorTransitionAnimation::~ColorTransitionAnimation() {
    // Nothing to clean up
}

void ColorTransitionAnimation::begin() {
    BaseAnimation::begin();
}

void ColorTransitionAnimation::update(Adafruit_NeoPixel& strip, float currentTime) {
    if (!isInitialized) return;

    // Calculate progress (0.0 to 1.0) within the animation length
    float progress = fmod(currentTime, length) / length;
    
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
    for (int i = 0; i < strip.numPixels(); i++) {
        strip.setPixelColor(i, strip.Color(currentR, currentG, currentB));
    }
}

void ColorTransitionAnimation::finish(Adafruit_NeoPixel& strip) {
    // Ensure the final frame (end color) is applied
    for (int i = 0; i < strip.numPixels(); i++) {
        strip.setPixelColor(i, endColor);
    }
}

void ColorTransitionAnimation::setData(JsonDocument& data) {
    // Parse JSON data for ColorTransitionAnimation
    if (data.containsKey(AnimationJsonKeys::ColorTransitionAnimation::START_COLOR)) {
        JsonObject startColorObj = data[AnimationJsonKeys::ColorTransitionAnimation::START_COLOR];
        if (startColorObj.containsKey(AnimationJsonKeys::ColorKeys::RED) && 
            startColorObj.containsKey(AnimationJsonKeys::ColorKeys::GREEN) && 
            startColorObj.containsKey(AnimationJsonKeys::ColorKeys::BLUE)) {
            uint8_t r = startColorObj[AnimationJsonKeys::ColorKeys::RED];
            uint8_t g = startColorObj[AnimationJsonKeys::ColorKeys::GREEN];
            uint8_t b = startColorObj[AnimationJsonKeys::ColorKeys::BLUE];
            startColor = Adafruit_NeoPixel::Color(r, g, b);
        }
    }
    
    if (data.containsKey(AnimationJsonKeys::ColorTransitionAnimation::END_COLOR)) {
        JsonObject endColorObj = data[AnimationJsonKeys::ColorTransitionAnimation::END_COLOR];
        if (endColorObj.containsKey(AnimationJsonKeys::ColorKeys::RED) && 
            endColorObj.containsKey(AnimationJsonKeys::ColorKeys::GREEN) && 
            endColorObj.containsKey(AnimationJsonKeys::ColorKeys::BLUE)) {
            uint8_t r = endColorObj[AnimationJsonKeys::ColorKeys::RED];
            uint8_t g = endColorObj[AnimationJsonKeys::ColorKeys::GREEN];
            uint8_t b = endColorObj[AnimationJsonKeys::ColorKeys::BLUE];
            endColor = Adafruit_NeoPixel::Color(r, g, b);
        }
    }
}
