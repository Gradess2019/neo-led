#ifndef NEOCONTROLLER_H
#define NEOCONTROLLER_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "NeoLED/Animations/NeoAnimation.h"
#include "NeoLED/Animations/ColorTransitionAnimation.h"
#include "NeoLED/Animations/WaveAnimation.h"
#include "NeoLED/Core/NeoMixer.h"
#include "NeoLED/Core/NeoAnimationHandle.h"
#include "NeoLED/Core/NeoBuffer.h"
#include "NeoLED/NeoTypes.h"

template<uint16_t MAX_PIXELS = 256>
class NeoController {
public:
    NeoController(uint16_t numPixels, uint8_t pin, neoPixelType type = NEO_GRB + NEO_KHZ800);
    virtual ~NeoController();

    virtual void begin();
    virtual void update(float deltaTime);

    // New multi-animation API
    virtual NeoAnimationHandle play(AnimationType type, JsonDocument& data);
    virtual void stop(NeoAnimationHandle handle);
    virtual void stopAll();
    
    // Strip configuration methods
    virtual void setPin(uint8_t pin);
    virtual void updateType(neoPixelType type);
    virtual void updateLength(uint16_t numPixels);

    uint16_t getPixelCount() const { return pixelCount; }
    bool isInitialized() const { return isInitializedFlag; }

protected:
    Adafruit_NeoPixel strip;
    bool isInitializedFlag;
    uint16_t pixelCount;
    
    // Animation pool and management
    static const uint8_t MAX_ANIMATIONS = 4;
    NeoAnimation<MAX_PIXELS>* animationPool[MAX_ANIMATIONS];
    uint16_t generationTable[MAX_ANIMATIONS];
    bool activeSlots[MAX_ANIMATIONS];
    uint16_t nextGeneration;
    
    // Blending system
    NeoMixer<MAX_PIXELS> mixer;
    NeoBuffer<MAX_PIXELS> scratchBuffers[MAX_ANIMATIONS];
    
    // Static animation objects - no dynamic allocation
    ColorTransitionAnimation<MAX_PIXELS> colorTransitionAnim;
    WaveAnimation<MAX_PIXELS> waveAnim;
    
    virtual NeoAnimation<MAX_PIXELS>* createAnimation(AnimationType type);
    virtual uint8_t findFreeSlot();
    virtual void freeSlot(uint8_t slotIndex);
};

#endif // NEOCONTROLLER_H
