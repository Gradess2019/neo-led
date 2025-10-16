#include "NeoLED/Core/NeoController.h"

template<uint16_t MAX_PIXELS>
NeoController<MAX_PIXELS>::NeoController(uint16_t numPixels, uint8_t pin, neoPixelType type) 
    : strip(numPixels, pin, type), colorTransitionAnim(), waveAnim() {
    pixelCount = numPixels;
    isInitializedFlag = false;
    nextGeneration = 1;
    
    // Initialize animation pool
    for (uint8_t i = 0; i < MAX_ANIMATIONS; i++) {
        animationPool[i] = nullptr;
        generationTable[i] = 0;
        activeSlots[i] = false;
    }
}

template<uint16_t MAX_PIXELS>
NeoController<MAX_PIXELS>::~NeoController() {
    // No dynamic allocation to clean up
}

template<uint16_t MAX_PIXELS>
void NeoController<MAX_PIXELS>::begin() {
    strip.begin();
    strip.clear();
    strip.show();
    
    // Initialize mixer
    mixer.begin(pixelCount);
    
    // Initialize scratch buffers
    for (uint8_t i = 0; i < MAX_ANIMATIONS; i++) {
        scratchBuffers[i].begin(pixelCount);
    }
    
    isInitializedFlag = true;
}

template<uint16_t MAX_PIXELS>
void NeoController<MAX_PIXELS>::update(float deltaTime) {
    if (!isInitializedFlag) {
        return;
    }

    // Start frame composition
    mixer.startFrame();
    
    // Process each active animation
    for (uint8_t i = 0; i < MAX_ANIMATIONS; i++) {
        if (activeSlots[i] && animationPool[i] != nullptr) {
            // Clear scratch buffer
            scratchBuffers[i].clear();
            
            // Render animation to scratch buffer
            animationPool[i]->render(deltaTime, scratchBuffers[i]);
            
            // Compose into mixer
            mixer.compose(scratchBuffers[i], animationPool[i]->getBlendMode());
        }
    }
    
    // Write final result to strip
    const NeoBuffer<MAX_PIXELS>& finalBuffer = mixer.getFinalBuffer();
    for (uint16_t i = 0; i < pixelCount; i++) {
        strip.setPixelColor(i, finalBuffer.getPixel(i));
    }
    strip.show();
}

template<uint16_t MAX_PIXELS>
NeoAnimationHandle NeoController<MAX_PIXELS>::play(AnimationType type, JsonDocument& data) {
    if (!isInitializedFlag) {
        return NeoAnimationHandle(); // Invalid handle
    }
    
    // Find free slot
    uint8_t slotIndex = findFreeSlot();
    if (slotIndex == MAX_ANIMATIONS) {
        return NeoAnimationHandle(); // No free slots
    }
    
    // Create animation
    NeoAnimation<MAX_PIXELS>* animation = createAnimation(type);
    if (animation == nullptr) {
        return NeoAnimationHandle(); // Failed to create animation
    }
    
    // Configure animation
    animation->begin();
    animation->play(pixelCount, data);
    animation->setLoop(true);
    
    // Store in pool
    animationPool[slotIndex] = animation;
    activeSlots[slotIndex] = true;
    generationTable[slotIndex] = nextGeneration++;
    
    return NeoAnimationHandle(slotIndex, generationTable[slotIndex]);
}

template<uint16_t MAX_PIXELS>
void NeoController<MAX_PIXELS>::stop(NeoAnimationHandle handle) {
    if (!handle.isValid() || handle.slotIndex >= MAX_ANIMATIONS) {
        return;
    }
    
    uint8_t slotIndex = handle.slotIndex;
    if (activeSlots[slotIndex] && generationTable[slotIndex] == handle.generation) {
        // Stop and reset animation
        if (animationPool[slotIndex] != nullptr) {
            animationPool[slotIndex]->stop();
        }
        
        // Free the slot
        freeSlot(slotIndex);
    }
}

template<uint16_t MAX_PIXELS>
void NeoController<MAX_PIXELS>::stopAll() {
    for (uint8_t i = 0; i < MAX_ANIMATIONS; i++) {
        if (activeSlots[i] && animationPool[i] != nullptr) {
            animationPool[i]->stop();
        }
        freeSlot(i);
    }
}

template<uint16_t MAX_PIXELS>
void NeoController<MAX_PIXELS>::setPin(uint8_t pin) {
    strip.setPin(pin);
}

template<uint16_t MAX_PIXELS>
void NeoController<MAX_PIXELS>::updateType(neoPixelType type) {
    strip.updateType(type);
}

template<uint16_t MAX_PIXELS>
void NeoController<MAX_PIXELS>::updateLength(uint16_t numPixels) {
    if (numPixels > MAX_PIXELS) {
        numPixels = MAX_PIXELS;
    }
    pixelCount = numPixels;
    strip.updateLength(numPixels);
    
    // Update mixer and scratch buffers
    mixer.begin(pixelCount);
    for (uint8_t i = 0; i < MAX_ANIMATIONS; i++) {
        scratchBuffers[i].begin(pixelCount);
    }
}

template<uint16_t MAX_PIXELS>
NeoAnimation<MAX_PIXELS>* NeoController<MAX_PIXELS>::createAnimation(AnimationType type) {
    switch (type) {
        case AnimationType::ColorTransitionAnimation:
            return &colorTransitionAnim;
        case AnimationType::Wave:
            return &waveAnim;
        default:
            return nullptr;
    }
}

template<uint16_t MAX_PIXELS>
uint8_t NeoController<MAX_PIXELS>::findFreeSlot() {
    for (uint8_t i = 0; i < MAX_ANIMATIONS; i++) {
        if (!activeSlots[i]) {
            return i;
        }
    }
    return MAX_ANIMATIONS; // No free slots
}

template<uint16_t MAX_PIXELS>
void NeoController<MAX_PIXELS>::freeSlot(uint8_t slotIndex) {
    if (slotIndex < MAX_ANIMATIONS) {
        animationPool[slotIndex] = nullptr;
        activeSlots[slotIndex] = false;
        generationTable[slotIndex] = 0;
    }
}