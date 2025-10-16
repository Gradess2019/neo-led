#include "NeoLED/Animations/NeoAnimation.h"

NeoAnimation::NeoAnimation() : length(1.0f) {
    isInitialized = false;
    currentTime = 0.0f;
    playRate = 1.0f;
    isActive = false;
    loopEnabled = false;
    reverseEnabled = false;
    blendMode = NeoBlendMode::ADDITIVE;
    pixelCount = 0;
}

NeoAnimation::NeoAnimation(float length) : length(length) {
    isInitialized = false;
    currentTime = 0.0f;
    playRate = 1.0f;
    isActive = false;
    loopEnabled = false;
    reverseEnabled = false;
    blendMode = NeoBlendMode::ADDITIVE;
    pixelCount = 0;
}

NeoAnimation::~NeoAnimation() {
    // Nothing to clean up
}

void NeoAnimation::begin() {
    isInitialized = true;
}

void NeoAnimation::render(float deltaTime, NeoBuffer& outBuffer) {
    if (!isInitialized || !isActive) {
        return;
    }

    // Calculate time delta with playrate (convert deltaTime from ms to seconds)
    float timeDelta = (deltaTime / 1000.0f) * playRate;
    
    // Apply reverse direction if enabled
    if (reverseEnabled) {
        currentTime -= timeDelta;
        
        // Check if animation has gone before the start
        if (currentTime <= 0.0f) {
            currentTime = 0.0f;
            // Call finish to ensure first frame is applied
            finish(outBuffer);
            
            if (loopEnabled) {
                // Restart animation from end
                currentTime = length;
            } else {
                isActive = false;
            }
            return;
        }
    } else {
        currentTime += timeDelta;
        
        // Check if animation has exceeded its length
        if (currentTime >= length) {
            // Call finish to ensure last frame is applied
            finish(outBuffer);
            
            if (loopEnabled) {
                // Restart animation from beginning
                currentTime = 0.0f;
            } else {
                isActive = false;
            }
            return;
        }
    }

    // Update the animation - derived classes should override this
    updateAnimation(outBuffer);
}

void NeoAnimation::finish(NeoBuffer& outBuffer) {
    // Base implementation - does nothing
    // Derived classes should override this method to ensure final frame is applied
}

void NeoAnimation::play(uint16_t pixelCount, JsonDocument& data) {
    this->pixelCount = pixelCount;
    this->setData(data);
    isActive = true;
}

void NeoAnimation::setData(JsonDocument& data) {
    // Base implementation - does nothing
    // Derived classes should override this method to handle their specific data
}

void NeoAnimation::setPlayRate(float rate) {
    playRate = rate;
}

void NeoAnimation::setLoop(bool loop) {
    loopEnabled = loop;
}

void NeoAnimation::setReverse(bool reverse) {
    reverseEnabled = reverse;
    
    // If switching to reverse and not currently playing, start from the end
    if (reverse && !isActive) {
        currentTime = length;
    }
}

void NeoAnimation::pause() {
    isActive = false;
}

void NeoAnimation::stop() {
    isActive = false;
    currentTime = 0.0f;
}

void NeoAnimation::reset() {
    isActive = false;
    currentTime = 0.0f;
}