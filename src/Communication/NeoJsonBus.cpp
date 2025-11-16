#include "NeoLED/Communication/NeoJsonBus.h"
#include "NeoLED/Core/NeoController.h"
#include "NeoLED/NeoUtils.h"

NeoJsonBus::NeoJsonBus() : controller(nullptr) {
}

void NeoJsonBus::start(NeoController* controller) {
    this->controller = controller;
}

bool NeoJsonBus::onMessage(JsonDocument& doc) {
    if (controller == nullptr) {
        return false;
    }
    
    // Check if JSON contains required keys
    if (!doc.containsKey(JsonKeys::AnimationController::ANIMATION_TYPE) ||
        !doc.containsKey(JsonKeys::AnimationController::ANIMATION_ID)) {
        return false;
    }
    
    // Parse animation type from int
    int typeInt = doc[JsonKeys::AnimationController::ANIMATION_TYPE].as<int>();
    AnimationType type = NeoUtils::parseAnimationType(typeInt);
    if (type == AnimationType::None && typeInt != 0) {
        // Invalid type
        return false;
    }
    
    // Get animation ID (slot index)
    int animationId = doc[JsonKeys::AnimationController::ANIMATION_ID].as<int>();
    if (animationId < 0 || animationId >= NEO_MAX_ANIMATIONS) {
        return false;
    }
    
    uint8_t slotIndex = static_cast<uint8_t>(animationId);
    
    // If type is None, stop any animation at this slot
    if (type == AnimationType::None) {
        NeoAnimationHandle handle = controller->getHandleAt(slotIndex);
        if (handle.isValid()) {
            controller->stop(handle);
        }
        return true;
    }
    
    // Get handle at this slot to check if animation is active and type matches
    NeoAnimationHandle handle = controller->getHandleAt(slotIndex);
    
    if (handle.isValid() && handle.animationType == type) {
        // Animation is active and type matches - update its data
        controller->updateData(handle, doc);
        return true;
    } else {
        // Animation is not active or type doesn't match - play from beginning at this index
        NeoAnimationHandle newHandle = controller->playAt(slotIndex, type, doc);
        return newHandle.isValid();
    }
}

