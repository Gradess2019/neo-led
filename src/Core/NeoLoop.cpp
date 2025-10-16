#include "NeoLED/Core/NeoLoop.h"
#include "NeoLED/Core/NeoController.h"

template<uint16_t MAX_PIXELS>
NeoLoop<MAX_PIXELS>::NeoLoop() {
    lastUpdateTime = 0;
    deltaTime = 0.0f;
    isInitialized = false;
    controllerCount = 0;
    
    // Initialize controller array
    for (int i = 0; i < MAX_CONTROLLERS; i++) {
        controllers[i] = nullptr;
    }
}

template<uint16_t MAX_PIXELS>
NeoLoop<MAX_PIXELS>::~NeoLoop() {
    // Nothing to clean up
}

template<uint16_t MAX_PIXELS>
void NeoLoop<MAX_PIXELS>::begin() {
    isInitialized = true;
    lastUpdateTime = millis();
    
    // Initialize all already registered controllers
    for (int i = 0; i < controllerCount; i++) {
        if (controllers[i] != nullptr) {
            controllers[i]->begin();
        }
    }
}

template<uint16_t MAX_PIXELS>
void NeoLoop<MAX_PIXELS>::update() {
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
    
    // Update all registered controllers
    for (int i = 0; i < controllerCount; i++) {
        if (controllers[i] != nullptr) {
            controllers[i]->update(deltaTime);
        }
    }
}

template<uint16_t MAX_PIXELS>
void NeoLoop<MAX_PIXELS>::registerController(NeoController<MAX_PIXELS>* controller) {
    if (controllerCount < MAX_CONTROLLERS && controller != nullptr) {
        controllers[controllerCount] = controller;
        controllerCount++;
        
        // If NeoLoop is already initialized, initialize the controller too
        if (isInitialized) {
            controller->begin();
        }
    }
}

template<uint16_t MAX_PIXELS>
void NeoLoop<MAX_PIXELS>::unregisterController(NeoController<MAX_PIXELS>* controller) {
    for (int i = 0; i < controllerCount; i++) {
        if (controllers[i] == controller) {
            // Stop the controller before removing it
            controller->stopAll();
            
            // Shift remaining controllers down
            for (int j = i; j < controllerCount - 1; j++) {
                controllers[j] = controllers[j + 1];
            }
            controllerCount--;
            controllers[controllerCount] = nullptr;
            break;
        }
    }
}

template<uint16_t MAX_PIXELS>
float NeoLoop<MAX_PIXELS>::getFPS() const {
    if (deltaTime > 0.0f) {
        return 1000.0f / deltaTime;
    }
    return 0.0f;
}