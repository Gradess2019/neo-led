#include "NeoLED/Core/NeoLoop.h"
#include "NeoLED/Core/NeoController.h"

NeoLoop::NeoLoop() : lastUpdateTime(0), deltaTime(0.0f), isInitialized(false), controllerCount(0) {
    // Initialize controller array
    for (int i = 0; i < MAX_CONTROLLERS; i++) {
        controllers[i] = nullptr;
    }
}

NeoLoop::~NeoLoop() {
    // Nothing to clean up
}

void NeoLoop::begin() {
    isInitialized = true;
    lastUpdateTime = millis();

    // Initialize all already registered controllers
    for (int i = 0; i < controllerCount; i++) {
        if (controllers[i] != nullptr) {
            controllers[i]->begin();
        }
    }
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
    
    // Update all registered controllers
    for (int i = 0; i < controllerCount; i++) {
        if (controllers[i] != nullptr) {
            controllers[i]->update(deltaTime);
        }
    }
}

void NeoLoop::registerController(NeoController* controller) {
    if (controller == nullptr || controllerCount >= MAX_CONTROLLERS) {
        return;
    }
    
    // Check if controller is already registered
    for (int i = 0; i < controllerCount; i++) {
        if (controllers[i] == controller) {
            return; // Already registered
        }
    }
    
    // Add controller
    controllers[controllerCount] = controller;
    controllerCount++;

    if (isInitialized) {
        controller->begin();
    }
}

void NeoLoop::unregisterController(NeoController* controller) {
    if (controller == nullptr) return;
    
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

float NeoLoop::getFPS() const {
    if (deltaTime > 0.0f) {
        return 1000.0f / deltaTime;
    }
    return 0.0f;
}