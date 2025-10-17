#include "NeoLED/Core/NeoController.h"
#include <ArduinoJson.h>

NeoController::NeoController(uint16_t numPixels, uint8_t pin, neoPixelType type) 
    : strip(numPixels, pin, type), pixelCount(numPixels), isInitializedFlag(false), nextGeneration(1),
      defaultColorCorrection(255, 255, 255) {
    
    // Initialize color correction
    colorCorrection = &defaultColorCorrection;
    
    // Initialize animation pool
    for (uint8_t i = 0; i < NEO_MAX_ANIMATIONS; i++) {
        animationPool[i] = nullptr;
        generationTable[i] = 0;
        activeSlots[i] = false;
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
        if (activeSlots[i] && animationPool[i] != nullptr) {
            // Clear scratch buffer
            scratchBuffers[i].clear();
            
            // Render animation to scratch buffer
            animationPool[i]->render(deltaTime, scratchBuffers[i]);
            
            // Compose into mixer
            mixer.compose(scratchBuffers[i], animationPool[i]->getBlendMode());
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
    
    // Create animation
    NeoAnimation* animation = createAnimation(type);
    if (animation == nullptr) {
        return NeoAnimationHandle::invalid();
    }
    
    // Configure animation
    animation->begin();
    animation->play(pixelCount, data);
    
    // Store in pool
    animationPool[slotIndex] = animation;
    activeSlots[slotIndex] = true;
    generationTable[slotIndex] = nextGeneration++;
    
    return {slotIndex, generationTable[slotIndex]};
}

void NeoController::stop(NeoAnimationHandle handle) {
    if (!handle.isValid() || handle.slotIndex >= NEO_MAX_ANIMATIONS) return;
    
    uint8_t slotIndex = handle.slotIndex;
    if (activeSlots[slotIndex] && generationTable[slotIndex] == handle.generation) {
        // Stop the animation
        if (animationPool[slotIndex] != nullptr) {
            animationPool[slotIndex]->stop();
        }
        
        // Free the slot
        freeSlot(slotIndex);
    }
}

void NeoController::stopAll() {
    for (uint8_t i = 0; i < NEO_MAX_ANIMATIONS; i++) {
        if (activeSlots[i] && animationPool[i] != nullptr) {
            animationPool[i]->stop();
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

NeoAnimation* NeoController::createAnimation(AnimationType type) {
    switch (type) {
        case AnimationType::ColorTransitionAnimation:
            return &colorTransitionAnim;
        case AnimationType::Wave:
            return &waveAnim;
        default:
            return nullptr;
    }
}

uint8_t NeoController::findFreeSlot() {
    for (uint8_t i = 0; i < NEO_MAX_ANIMATIONS; i++) {
        if (!activeSlots[i]) {
            return i;
        }
    }
    return 0xFF; // No free slots
}

void NeoController::freeSlot(uint8_t slotIndex) {
    if (slotIndex < NEO_MAX_ANIMATIONS) {
        animationPool[slotIndex] = nullptr;
        activeSlots[slotIndex] = false;
        generationTable[slotIndex] = 0;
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

void NeoController::setPlayRate(NeoAnimationHandle handle, float rate) {
    if (!handle.isValid() || handle.slotIndex >= NEO_MAX_ANIMATIONS) return;
    
    uint8_t slotIndex = handle.slotIndex;
    if (activeSlots[slotIndex] && generationTable[slotIndex] == handle.generation) {
        if (animationPool[slotIndex] != nullptr) {
            animationPool[slotIndex]->setPlayRate(rate);
        }
    }
}

void NeoController::setLoop(NeoAnimationHandle handle, bool loop) {
    if (!handle.isValid() || handle.slotIndex >= NEO_MAX_ANIMATIONS) return;
    
    uint8_t slotIndex = handle.slotIndex;
    if (activeSlots[slotIndex] && generationTable[slotIndex] == handle.generation) {
        if (animationPool[slotIndex] != nullptr) {
            animationPool[slotIndex]->setLoop(loop);
        }
    }
}

void NeoController::setReverse(NeoAnimationHandle handle, bool reverse) {
    if (!handle.isValid() || handle.slotIndex >= NEO_MAX_ANIMATIONS) return;
    
    uint8_t slotIndex = handle.slotIndex;
    if (activeSlots[slotIndex] && generationTable[slotIndex] == handle.generation) {
        if (animationPool[slotIndex] != nullptr) {
            animationPool[slotIndex]->setReverse(reverse);
        }
    }
}

void NeoController::setBlendMode(NeoAnimationHandle handle, NeoBlendMode mode) {
    if (!handle.isValid() || handle.slotIndex >= NEO_MAX_ANIMATIONS) return;
    
    uint8_t slotIndex = handle.slotIndex;
    if (activeSlots[slotIndex] && generationTable[slotIndex] == handle.generation) {
        if (animationPool[slotIndex] != nullptr) {
            animationPool[slotIndex]->setBlendMode(mode);
        }
    }
}