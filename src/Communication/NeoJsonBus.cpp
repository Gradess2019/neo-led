#include "NeoLED/Communication/NeoJsonBus.h"
#include "NeoLED/Core/NeoController.h"

NeoJsonBus::NeoJsonBus() : controller(nullptr) {
}

void NeoJsonBus::start(NeoController* controller) {
    this->controller = controller;
}

bool NeoJsonBus::onMessage(JsonDocument& doc) {
    if (controller == nullptr) {
        return false;
    }
    
    // TODO: Determine animation type and forward to controller
    return false;
}

