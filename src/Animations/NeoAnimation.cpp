#include "NeoLED/Animations/NeoAnimation.h"

NeoAnimation::NeoAnimation() : length(1.0f) {
    isInitialized = false;
}

NeoAnimation::NeoAnimation(float length) : length(length) {
    isInitialized = false;
}

NeoAnimation::~NeoAnimation() {
    // Nothing to clean up
}

void NeoAnimation::begin() {
    isInitialized = true;
}

void NeoAnimation::update(Adafruit_NeoPixel& strip, float currentTime) {
    // Base implementation - does nothing
    // Derived classes should override this method
}

void NeoAnimation::finish(Adafruit_NeoPixel& strip) {
    // Base implementation - does nothing
    // Derived classes should override this method to ensure final frame is applied
}

void NeoAnimation::setData(JsonDocument& data) {
    // Base implementation - does nothing
    // Derived classes should override this method to handle their specific data
}
