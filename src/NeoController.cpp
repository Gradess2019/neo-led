#include "NeoController.h"

NeoController::NeoController(uint16_t numPixels, uint8_t pin, neoPixelType type) 
    : strip(numPixels, pin, type), colorTransitionAnim() {
    currentAnimation = nullptr;
    currentAnimationType = AnimationType::None;
    currentTime = 0.0f;
    playRate = 1.0f;
    isActive = false;
    isInitialized = false;
    loopEnabled = false;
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

    // Update current time with playrate (convert deltaTime from ms to seconds)
    currentTime += (deltaTime / 1000.0f) * playRate;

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

void NeoController::setColorTransitionColors(uint32_t startColor, uint32_t endColor) {
    if (currentAnimationType == AnimationType::ColorTransitionAnimation) {
        colorTransitionAnim.setStartColor(startColor);
        colorTransitionAnim.setEndColor(endColor);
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
