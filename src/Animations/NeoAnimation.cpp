#include "NeoLED/Animations/NeoAnimation.h"

template<uint16_t MAX_PIXELS>
NeoAnimation<MAX_PIXELS>::NeoAnimation() : length(1.0f) {
    isInitialized = false;
    currentTime = 0.0f;
    playRate = 1.0f;
    isActive = false;
    loopEnabled = false;
    reverseEnabled = false;
    blendMode = NeoBlendMode::ADDITIVE;
    pixelCount = 0;
}

template<uint16_t MAX_PIXELS>
NeoAnimation<MAX_PIXELS>::NeoAnimation(float length) : length(length) {
    isInitialized = false;
    currentTime = 0.0f;
    playRate = 1.0f;
    isActive = false;
    loopEnabled = false;
    reverseEnabled = false;
    blendMode = NeoBlendMode::ADDITIVE;
    pixelCount = 0;
}

template<uint16_t MAX_PIXELS>
NeoAnimation<MAX_PIXELS>::~NeoAnimation() {
    // Nothing to clean up
}

template<uint16_t MAX_PIXELS>
void NeoAnimation<MAX_PIXELS>::begin() {
    isInitialized = true;
}

template<uint16_t MAX_PIXELS>
void NeoAnimation<MAX_PIXELS>::render(float deltaTime, NeoBuffer<MAX_PIXELS>& outBuffer) {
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

template<uint16_t MAX_PIXELS>
void NeoAnimation<MAX_PIXELS>::finish(NeoBuffer<MAX_PIXELS>& outBuffer) {
    // Base implementation - does nothing
    // Derived classes should override this method to ensure final frame is applied
}

template<uint16_t MAX_PIXELS>
void NeoAnimation<MAX_PIXELS>::play(uint16_t pixelCount, JsonDocument& data) {
    this->pixelCount = pixelCount;
    this->setData(data);
    isActive = true;
}

template<uint16_t MAX_PIXELS>
void NeoAnimation<MAX_PIXELS>::setData(JsonDocument& data) {
    // Base implementation - does nothing
    // Derived classes should override this method to handle their specific data
}

template<uint16_t MAX_PIXELS>
void NeoAnimation<MAX_PIXELS>::setPlayRate(float rate) {
    playRate = rate;
}

template<uint16_t MAX_PIXELS>
void NeoAnimation<MAX_PIXELS>::setLoop(bool loop) {
    loopEnabled = loop;
}

template<uint16_t MAX_PIXELS>
void NeoAnimation<MAX_PIXELS>::setReverse(bool reverse) {
    reverseEnabled = reverse;
    
    // If switching to reverse and not currently playing, start from the end
    if (reverse && !isActive) {
        currentTime = length;
    }
}

template<uint16_t MAX_PIXELS>
void NeoAnimation<MAX_PIXELS>::pause() {
    isActive = false;
}

template<uint16_t MAX_PIXELS>
void NeoAnimation<MAX_PIXELS>::stop() {
    isActive = false;
    currentTime = 0.0f;
}

template<uint16_t MAX_PIXELS>
void NeoAnimation<MAX_PIXELS>::reset() {
    isActive = false;
    currentTime = 0.0f;
}
