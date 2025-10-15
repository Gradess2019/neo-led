#include "NeoLED/Core/NeoController.h"

NeoController::NeoController(uint16_t numPixels, uint8_t pin, neoPixelType type) 
    : strip(numPixels, pin, type), colorTransitionAnim(), waveAnim() {
    currentAnimation = nullptr;
    currentAnimationType = AnimationType::None;
    isInitialized = false;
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
    if (!isInitialized || !currentAnimation) {
        return;
    }

    // Delegate to the animation's update method
    currentAnimation->update(strip, deltaTime);
    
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
    if (currentAnimation) {
        currentAnimation->setPlayRate(rate);
    }
}

void NeoController::setLoop(bool loop) {
    if (currentAnimation) {
        currentAnimation->setLoop(loop);
    }
}

void NeoController::setReverse(bool reverse) {
    if (currentAnimation) {
        currentAnimation->setReverse(reverse);
    }
}

void NeoController::play() {
    if (currentAnimation) {
        currentAnimation->play();
    }
    lastUpdateTime = millis();
}

void NeoController::pause() {
    if (currentAnimation) {
        currentAnimation->pause();
    }
}

void NeoController::stop() {
    if (currentAnimation) {
        currentAnimation->stop();
    }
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
        currentAnimation->stop();
        strip.show();
    }
}
