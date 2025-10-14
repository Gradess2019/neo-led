#include "NeoLED/Animations/BaseAnimation.h"

BaseAnimation::BaseAnimation() : length(1.0f) {
    isInitialized = false;
}

BaseAnimation::BaseAnimation(float length) : length(length) {
    isInitialized = false;
}

BaseAnimation::~BaseAnimation() {
    // Nothing to clean up
}

void BaseAnimation::begin() {
    isInitialized = true;
}

void BaseAnimation::update(Adafruit_NeoPixel& strip, float currentTime) {
    // Base implementation - does nothing
    // Derived classes should override this method
}

void BaseAnimation::finish(Adafruit_NeoPixel& strip) {
    // Base implementation - does nothing
    // Derived classes should override this method to ensure final frame is applied
}

void BaseAnimation::setData(JsonDocument& data) {
    // Base implementation - does nothing
    // Derived classes should override this method to handle their specific data
}
