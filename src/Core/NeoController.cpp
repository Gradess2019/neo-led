#include "NeoLED/Core/NeoController.h"
#include <ArduinoJson.h>

NeoController::NeoController(uint16_t numPixels, uint8_t pin, neoPixelType type) 
    : strip(numPixels, pin, type), pixelCount(numPixels), isInitializedFlag(false), nextGeneration(1),
      defaultColorCorrection(255, 255, 255) {
    
    // Initialize color correction
    colorCorrection = &defaultColorCorrection;
    
    // Initialize animation slots
    for (uint8_t i = 0; i < NEO_MAX_ANIMATIONS; i++) {
        animationSlots[i] = NeoAnimationSlot();
    }
    
    // Initialize pool usage flags
    for (uint8_t i = 0; i < NEO_POOL_SIZE_PER_TYPE; i++) {
        colorTransitionUsed[i] = false;
        waveUsed[i] = false;
        colorFillUsed[i] = false;
        twinkleUsed[i] = false;
        sweepRevealUsed[i] = false;
        tilesRevealUsed[i] = false;
        sunriseRevealUsed[i] = false;
    }
}

NeoController::~NeoController() {
    // Nothing to clean up - no dynamic allocation
}

void NeoController::begin() {
    strip.begin();
    strip.show(); // Clear the strip
    isInitializedFlag = true;
    
    // Initialize mixer
    mixer.begin(pixelCount);
    
    // Initialize scratch buffers
    for (uint8_t i = 0; i < NEO_MAX_ANIMATIONS; i++) {
        scratchBuffers[i].begin(pixelCount);
    }
}

void NeoController::update(float deltaTime) {
    if (!isInitializedFlag) return;
    
    // Start a new frame
    mixer.startFrame();
    
    // Update all active animations
    for (uint8_t i = 0; i < NEO_MAX_ANIMATIONS; i++) {
        if (animationSlots[i].isActive()) {
            // Clear scratch buffer
            scratchBuffers[i].clear();
            
            // Render animation to scratch buffer
            animationSlots[i].animation->render(deltaTime, scratchBuffers[i]);
            
            // Compose into mixer
            mixer.compose(scratchBuffers[i], animationSlots[i].animation->getBlendMode());
        }
        // else if animation instance is valid but not active - free the slot
        else if (animationSlots[i].animation != nullptr) {
            returnToPool(animationSlots[i].handle.animationType, 
                         animationSlots[i].handle.typePoolIndex);
            freeSlot(i);
        }
    }
    
    // Apply final result to NeoPixel strip
    const NeoBuffer& finalBuffer = mixer.getFinalBuffer();
    for (uint16_t i = 0; i < pixelCount; i++) {
        strip.setPixelColor(i, colorCorrection->correctColor(finalBuffer.getPixel(i)));
    }
    strip.show();
}

NeoAnimationHandle NeoController::play(AnimationType type, JsonDocument& data) {
    if (!isInitializedFlag) return NeoAnimationHandle::invalid();
    
    // Find a free slot
    uint8_t slotIndex = findFreeSlot();
    if (slotIndex == 0xFF) {
        return NeoAnimationHandle::invalid(); // No free slots
    }
    
    // Find a free instance in the requested type's pool
    uint8_t poolIndex = findFreePoolInstance(type);
    if (poolIndex == 0xFF) {
        return NeoAnimationHandle::invalid(); // Pool exhausted
    }
    
    // Get the animation instance from the pool
    NeoAnimation* animation = getPoolInstance(type, poolIndex);
    if (animation == nullptr) {
        return NeoAnimationHandle::invalid();
    }
    
    // Configure animation
    animation->begin();
    animation->play(pixelCount, data);

    // Store in slot with embedded handle
    animationSlots[slotIndex].handle = {slotIndex, nextGeneration++, type, poolIndex};
    animationSlots[slotIndex].animation = animation;
    
    return animationSlots[slotIndex].handle;
}

NeoAnimationHandle NeoController::playAt(uint8_t slotIndex, AnimationType type, JsonDocument& data) {
    if (!isInitializedFlag || slotIndex >= NEO_MAX_ANIMATIONS) {
        return NeoAnimationHandle::invalid();
    }
    
    NeoAnimationSlot& slot = animationSlots[slotIndex];
    
    // Always stop and clean up existing animation if present
    // This ensures previous handles become invalid and prevents stale data issues
    if (slot.isActive()) {
        if (slot.animation != nullptr) {
            slot.animation->stop();
        }
        returnToPool(slot.handle.animationType, slot.handle.typePoolIndex);
        freeSlot(slotIndex);
    }
    
    // Slot is now empty - start new animation
    // Find a free instance in the requested type's pool
    uint8_t poolIndex = findFreePoolInstance(type);
    if (poolIndex == 0xFF) {
        return NeoAnimationHandle::invalid(); // Pool exhausted
    }
    
    // Get the animation instance from the pool
    NeoAnimation* animation = getPoolInstance(type, poolIndex);
    if (animation == nullptr) {
        return NeoAnimationHandle::invalid();
    }
    
    // Configure animation
    animation->begin();
    animation->play(pixelCount, data);

    // Store in slot with embedded handle
    slot.handle = {slotIndex, nextGeneration++, type, poolIndex};
    slot.animation = animation;
    
    return slot.handle;
}

void NeoController::stop(NeoAnimationHandle handle) {
    if (!handle.isValid() || handle.slotIndex >= NEO_MAX_ANIMATIONS) return;
    
    uint8_t slotIndex = handle.slotIndex;
    if (animationSlots[slotIndex].isActive() && animationSlots[slotIndex].handle == handle) {
        // Stop the animation
        if (animationSlots[slotIndex].animation != nullptr) {
            animationSlots[slotIndex].animation->stop();
        }
        
        // Return instance to pool using embedded handle
        returnToPool(animationSlots[slotIndex].handle.animationType, 
                     animationSlots[slotIndex].handle.typePoolIndex);
        
        // Free the slot
        freeSlot(slotIndex);
    }
}

void NeoController::stopAll() {
    for (uint8_t i = 0; i < NEO_MAX_ANIMATIONS; i++) {
        if (animationSlots[i].isActive()) {
            animationSlots[i].animation->stop();
            returnToPool(animationSlots[i].handle.animationType, 
                         animationSlots[i].handle.typePoolIndex);
        }
        freeSlot(i);
    }
}

void NeoController::setPin(uint8_t pin) {
    strip.setPin(pin);
}

void NeoController::updateType(neoPixelType type) {
    strip.updateType(type);
}

void NeoController::updateLength(uint16_t numPixels) {
    pixelCount = numPixels;
    strip.updateLength(numPixels);
    
    // Update mixer and scratch buffers
    mixer.begin(pixelCount);
    for (uint8_t i = 0; i < NEO_MAX_ANIMATIONS; i++) {
        scratchBuffers[i].begin(pixelCount);
    }
}

// createAnimation method removed - now handled by pool leasing

uint8_t NeoController::findFreeSlot() {
    for (uint8_t i = 0; i < NEO_MAX_ANIMATIONS; i++) {
        if (!animationSlots[i].isActive()) {
            return i;
        }
    }
    return 0xFF; // No free slots
}

void NeoController::freeSlot(uint8_t slotIndex) {
    if (slotIndex < NEO_MAX_ANIMATIONS) {
        animationSlots[slotIndex] = NeoAnimationSlot();
    }
}

uint8_t NeoController::findFreePoolInstance(AnimationType type) {
    switch (type) {
        case AnimationType::ColorTransitionAnimation:
            for (uint8_t i = 0; i < NEO_POOL_SIZE_PER_TYPE; i++) {
                if (!colorTransitionUsed[i]) {
                    return i;
                }
            }
            break;
        case AnimationType::Wave:
            for (uint8_t i = 0; i < NEO_POOL_SIZE_PER_TYPE; i++) {
                if (!waveUsed[i]) {
                    return i;
                }
            }
            break;
        case AnimationType::ColorFill:
            for (uint8_t i = 0; i < NEO_POOL_SIZE_PER_TYPE; i++) {
                if (!colorFillUsed[i]) {
                    return i;
                }
            }
            break;
        case AnimationType::Twinkle:
            for (uint8_t i = 0; i < NEO_POOL_SIZE_PER_TYPE; i++) {
                if (!twinkleUsed[i]) {
                    return i;
                }
            }
            break;
        case AnimationType::SweepReveal:
            for (uint8_t i = 0; i < NEO_POOL_SIZE_PER_TYPE; i++) {
                if (!sweepRevealUsed[i]) {
                    return i;
                }
            }
            break;
        case AnimationType::TilesReveal:
            for (uint8_t i = 0; i < NEO_POOL_SIZE_PER_TYPE; i++) {
                if (!tilesRevealUsed[i]) {
                    return i;
                }
            }
            break;
        case AnimationType::SunriseReveal:
            for (uint8_t i = 0; i < NEO_POOL_SIZE_PER_TYPE; i++) {
                if (!sunriseRevealUsed[i]) {
                    return i;
                }
            }
            break;
        default:
            break;
    }
    return 0xFF; // No free instances
}

NeoAnimation* NeoController::getPoolInstance(AnimationType type, uint8_t poolIndex) {
    if (poolIndex >= NEO_POOL_SIZE_PER_TYPE) return nullptr;
    
    switch (type) {
        case AnimationType::ColorTransitionAnimation:
            colorTransitionUsed[poolIndex] = true;
            return &colorTransitionPool[poolIndex];
        case AnimationType::Wave:
            waveUsed[poolIndex] = true;
            return &wavePool[poolIndex];
        case AnimationType::ColorFill:
            colorFillUsed[poolIndex] = true;
            return &colorFillPool[poolIndex];
        case AnimationType::Twinkle:
            twinkleUsed[poolIndex] = true;
            return &twinklePool[poolIndex];
        case AnimationType::SweepReveal:
            sweepRevealUsed[poolIndex] = true;
            return &sweepRevealPool[poolIndex];
        case AnimationType::TilesReveal:
            tilesRevealUsed[poolIndex] = true;
            return &tilesRevealPool[poolIndex];
        case AnimationType::SunriseReveal:
            sunriseRevealUsed[poolIndex] = true;
            return &sunriseRevealPool[poolIndex];
        default:
            return nullptr;
    }
}

void NeoController::returnToPool(AnimationType type, uint8_t poolIndex) {
    if (poolIndex >= NEO_POOL_SIZE_PER_TYPE) return;
    
    switch (type) {
        case AnimationType::ColorTransitionAnimation:
            colorTransitionUsed[poolIndex] = false;
            break;
        case AnimationType::Wave:
            waveUsed[poolIndex] = false;
            break;
        case AnimationType::ColorFill:
            colorFillUsed[poolIndex] = false;
            break;
        case AnimationType::Twinkle:
            twinkleUsed[poolIndex] = false;
            break;
        case AnimationType::SweepReveal:
            sweepRevealUsed[poolIndex] = false;
            break;
        case AnimationType::TilesReveal:
            tilesRevealUsed[poolIndex] = false;
            break;
        case AnimationType::SunriseReveal:
            sunriseRevealUsed[poolIndex] = false;
            break;
        default:
            break;
    }
}

void NeoController::setColorCorrection(NeoColorCorrection* correction) {
    if (correction != nullptr) {
        colorCorrection = correction;
    }
}

void NeoController::resetColorCorrection() {
    colorCorrection = &defaultColorCorrection;
}

void NeoController::updateData(NeoAnimationHandle handle, JsonDocument& data) {
    if (!handle.isValid() || handle.slotIndex >= NEO_MAX_ANIMATIONS) return;
    
    uint8_t slotIndex = handle.slotIndex;
    if (!animationSlots[slotIndex].isActive() || animationSlots[slotIndex].handle != handle) {
        Serial.println("Warning: Cannot update data - animation is not active or handle is invalid");
        return;
    }
    
    if (animationSlots[slotIndex].animation != nullptr) {
        animationSlots[slotIndex].animation->setData(data);
    }
}

void NeoController::setPlayRate(NeoAnimationHandle handle, float rate) {
    if (!handle.isValid() || handle.slotIndex >= NEO_MAX_ANIMATIONS) return;
    
    uint8_t slotIndex = handle.slotIndex;
    // Reject update if animation is not active (finished)
    if (!animationSlots[slotIndex].isActive() || animationSlots[slotIndex].handle != handle) {
        return;
    }
    
    if (animationSlots[slotIndex].animation != nullptr) {
        animationSlots[slotIndex].animation->setPlayRate(rate);
    }
}

void NeoController::setLoop(NeoAnimationHandle handle, bool loop) {
    if (!handle.isValid() || handle.slotIndex >= NEO_MAX_ANIMATIONS) return;
    
    uint8_t slotIndex = handle.slotIndex;
    
    // Check if animation is finished (not active)
    if (!animationSlots[slotIndex].isActive()) {
        // If trying to enable loop on a finished animation, warn and reject
        if (loop) {
            Serial.println("Warning: Cannot enable loop - animation has finished and was freed from pool");
        }
        return;
    }
    
    // Animation is active, check handle matches
    if (animationSlots[slotIndex].handle == handle) {
        if (animationSlots[slotIndex].animation != nullptr) {
            animationSlots[slotIndex].animation->setLoop(loop);
        }
    }
}

void NeoController::setReverse(NeoAnimationHandle handle, bool reverse) {
    if (!handle.isValid() || handle.slotIndex >= NEO_MAX_ANIMATIONS) return;
    
    uint8_t slotIndex = handle.slotIndex;
    // Reject update if animation is not active (finished)
    if (!animationSlots[slotIndex].isActive() || animationSlots[slotIndex].handle != handle) {
        return;
    }
    
    if (animationSlots[slotIndex].animation != nullptr) {
        animationSlots[slotIndex].animation->setReverse(reverse);
    }
}

void NeoController::setBlendMode(NeoAnimationHandle handle, NeoBlendMode mode) {
    if (!handle.isValid() || handle.slotIndex >= NEO_MAX_ANIMATIONS) return;
    
    uint8_t slotIndex = handle.slotIndex;
    // Reject update if animation is not active (finished)
    if (!animationSlots[slotIndex].isActive() || animationSlots[slotIndex].handle != handle) {
        return;
    }
    
    if (animationSlots[slotIndex].animation != nullptr) {
        animationSlots[slotIndex].animation->setBlendMode(mode);
    }
}

NeoAnimationHandle NeoController::getHandleAt(uint8_t slotIndex) const {
    if (slotIndex >= NEO_MAX_ANIMATIONS) {
        return NeoAnimationHandle::invalid();
    }
    
    if (animationSlots[slotIndex].isActive()) {
        return animationSlots[slotIndex].handle;
    }
    
    return NeoAnimationHandle::invalid();
}