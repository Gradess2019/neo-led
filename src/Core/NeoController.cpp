#include "NeoLED/Core/NeoController.h"

NeoController::NeoController(uint16_t numPixels, uint8_t pin, neoPixelType type) 
    : strip(numPixels, pin, type), colorTransitionAnim(), waveAnim() {
    currentAnimation = nullptr;
    currentAnimationType = AnimationType::None;
    currentTime = 0.0f;
    playRate = 1.0f;
    isActive = false;
    isInitialized = false;
    loopEnabled = false;
    reverseEnabled = false;
    lastUpdateTime = 0;
}

NeoController::~NeoController() {
    // No dynamic allocation to clean up
}

void NeoController::begin() {
    strip.begin();
    strip.clear();
    strip.show();
    isInitialized = true;
}

void NeoController::update(float deltaTime) {
    if (!isInitialized || !currentAnimation || !isActive) {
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
            currentAnimation->update(strip, currentTime);
            strip.show();
            
            if (loopEnabled) {
                // Restart animation from end
                currentTime = currentAnimation->getLength();
            } else {
                isActive = false;
            }
            return;
        }
    } else {
        currentTime += timeDelta;
        
        // Check if animation has exceeded its length
        if (currentTime >= currentAnimation->getLength()) {
            // Call finish to ensure last frame is applied
            finish();
            
            if (loopEnabled) {
                // Restart animation from beginning
                isActive = true;
            }
            return;
        }
    }

    // Update the animation
    currentAnimation->update(strip, currentTime);
    
    // Show the updated strip
    strip.show();
}

void NeoController::setAnimation(AnimationType type) {
    setCurrentAnimation(type);
    
    // Initialize the animation
    if (currentAnimation) {
        currentAnimation->begin();
    }
}

void NeoController::setPlayRate(float rate) {
    playRate = rate;
}

void NeoController::setLoop(bool loop) {
    loopEnabled = loop;
}

void NeoController::setReverse(bool reverse) {
    reverseEnabled = reverse;
    
    // If switching to reverse and not currently playing, start from the end
    if (reverse && !isActive && currentAnimation) {
        currentTime = currentAnimation->getLength();
    }
}

void NeoController::play() {
    isActive = true;
    lastUpdateTime = millis();
}

void NeoController::pause() {
    isActive = false;
}

void NeoController::stop() {
    isActive = false;
    currentTime = 0.0f;
    strip.clear();
    strip.show();
}

void NeoController::setCurrentAnimation(AnimationType type) {
    currentAnimationType = type;
    
    switch (type) {
        case AnimationType::None:
            currentAnimation = nullptr;
            break;
            
        case AnimationType::ColorTransitionAnimation:
            currentAnimation = &colorTransitionAnim;
            break;
            
        case AnimationType::Wave:
            currentAnimation = &waveAnim;
            break;
    }
}

void NeoController::setPin(uint8_t pin) {
    strip.setPin(pin);
}

void NeoController::updateType(neoPixelType type) {
    strip.updateType(type);
}

void NeoController::updateLength(uint16_t numPixels) {
    strip.updateLength(numPixels);
}

void NeoController::setAnimationData(JsonDocument& data) {
    if (currentAnimation) {
        currentAnimation->setData(data);
    }
}

void NeoController::finish() {
    if (currentAnimation) {
        currentAnimation->finish(strip);
        strip.show();
    }
    isActive = false;
    currentTime = 0.0f;
}
