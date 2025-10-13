#include "BaseAnimation.h"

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
