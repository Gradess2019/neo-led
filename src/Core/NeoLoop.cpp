#include "NeoLoop.h"

NeoLoop::NeoLoop() {
    lastUpdateTime = 0;
    deltaTime = 0.0f;
    isInitialized = false;
}

NeoLoop::~NeoLoop() {
    // Nothing to clean up
}

void NeoLoop::begin() {
    isInitialized = true;
    lastUpdateTime = millis();
}

void NeoLoop::update() {
    if (!isInitialized) {
        return;
    }
    
    unsigned long currentTime = millis();
    
    // Calculate delta time in milliseconds
    if (lastUpdateTime > 0) {
        deltaTime = currentTime - lastUpdateTime;
    } else {
        deltaTime = 0.0f;
    }
    
    lastUpdateTime = currentTime;
}

float NeoLoop::getFPS() const {
    if (deltaTime > 0.0f) {
        return 1000.0f / deltaTime;
    }
    return 0.0f;
}
