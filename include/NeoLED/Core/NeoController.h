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
#include "NeoLED/Core/NeoColorCorrection.h"
#include "NeoLED/Core/NeoSimpleColorCorrection.h"
#include "NeoLED/NeoTypes.h"
#include "NeoLED/NeoConstants.h"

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
    
    // Color correction methods
    void setColorCorrection(NeoColorCorrection* correction);
    void resetColorCorrection();
    
    // Animation control methods
    void setPlayRate(NeoAnimationHandle handle, float rate);
    void setLoop(NeoAnimationHandle handle, bool loop);
    void setReverse(NeoAnimationHandle handle, bool reverse);
    void setBlendMode(NeoAnimationHandle handle, NeoBlendMode mode);

protected:
    Adafruit_NeoPixel strip;
    bool isInitializedFlag;
    uint16_t pixelCount;
    
    // Animation pool and management
    NeoAnimation* animationPool[NEO_MAX_ANIMATIONS];
    uint16_t generationTable[NEO_MAX_ANIMATIONS];
    bool activeSlots[NEO_MAX_ANIMATIONS];
    uint16_t nextGeneration;
    
    // Blending system
    NeoMixer mixer;
    NeoBuffer scratchBuffers[NEO_MAX_ANIMATIONS];
    
    // Static animation objects - no dynamic allocation
    ColorTransitionAnimation colorTransitionAnim;
    WaveAnimation waveAnim;
    
    // Color correction
    NeoColorCorrection* colorCorrection;
    NeoSimpleColorCorrection defaultColorCorrection;
    
    virtual NeoAnimation* createAnimation(AnimationType type);
    virtual uint8_t findFreeSlot();
    virtual void freeSlot(uint8_t slotIndex);
};

#endif // NEOCONTROLLER_H