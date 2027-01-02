#ifndef NEOCONTROLLER_H
#define NEOCONTROLLER_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "NeoLED/Animations/NeoAnimation.h"
#include "NeoLED/Animations/ColorTransitionAnimation.h"
#include "NeoLED/Animations/WaveAnimation.h"
#include "NeoLED/Animations/ColorFillAnimation.h"
#include "NeoLED/Animations/TwinkleAnimation.h"
#include "NeoLED/Animations/SweepRevealAnimation.h"
#include "NeoLED/Animations/TilesRevealAnimation.h"
#include "NeoLED/Animations/SunriseRevealAnimation.h"
#include "NeoLED/Core/NeoMixer.h"
#include "NeoLED/Core/NeoAnimationHandle.h"
#include "NeoLED/Core/NeoAnimationSlot.h"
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
    virtual NeoAnimationHandle playAt(uint8_t slotIndex, AnimationType type, JsonDocument& data);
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

    // Dims the whole strip: 0 = dark, 1 = full power (default), 0.5 = half the power. Applied after the
    // gamma correction and rounded only once, so low levels don't turn black too early.
    void setOutputLevel(float level);
    float getOutputLevel() const { return outputLevel; }
    
    // Animation control methods
    void updateData(NeoAnimationHandle handle, JsonDocument& data);
    void setPlayRate(NeoAnimationHandle handle, float rate);
    void setLoop(NeoAnimationHandle handle, bool loop);
    void setReverse(NeoAnimationHandle handle, bool reverse);
    void setBlendMode(NeoAnimationHandle handle, NeoBlendMode mode);
    
    // Get handle at specific slot index (for external access)
    NeoAnimationHandle getHandleAt(uint8_t slotIndex) const;

protected:
    Adafruit_NeoPixel strip;
    bool isInitializedFlag;
    uint16_t pixelCount;
    
    // Animation slot table
    NeoAnimationSlot animationSlots[NEO_MAX_ANIMATIONS];
    uint16_t nextGeneration;
    
    // Blending system
    NeoMixer mixer;
    NeoBuffer scratchBuffers[NEO_MAX_ANIMATIONS];
    
    // Per-type object pools - no dynamic allocation
#if NEO_COLOR_TRANSITION
    ColorTransitionAnimation colorTransitionPool[NEO_POOL_SIZE_PER_TYPE];
#endif
#if NEO_WAVE
    WaveAnimation wavePool[NEO_POOL_SIZE_PER_TYPE];
#endif
    ColorFillAnimation colorFillPool[NEO_POOL_SIZE_PER_TYPE];
#if NEO_TWINKLE
    TwinkleAnimation twinklePool[NEO_POOL_SIZE_PER_TYPE];
#endif
    SweepRevealAnimation sweepRevealPool[NEO_POOL_SIZE_PER_TYPE];
    TilesRevealAnimation tilesRevealPool[NEO_POOL_SIZE_PER_TYPE];
    SunriseRevealAnimation sunriseRevealPool[NEO_POOL_SIZE_PER_TYPE];
    bool colorTransitionUsed[NEO_POOL_SIZE_PER_TYPE];
    bool waveUsed[NEO_POOL_SIZE_PER_TYPE];
    bool colorFillUsed[NEO_POOL_SIZE_PER_TYPE];
    bool twinkleUsed[NEO_POOL_SIZE_PER_TYPE];
    bool sweepRevealUsed[NEO_POOL_SIZE_PER_TYPE];
    bool tilesRevealUsed[NEO_POOL_SIZE_PER_TYPE];
    bool sunriseRevealUsed[NEO_POOL_SIZE_PER_TYPE];
    
    // Color correction
    NeoColorCorrection* colorCorrection;
    float outputLevel = 1.0f;
    NeoSimpleColorCorrection defaultColorCorrection;
    
    // createAnimation method removed - now handled by pool leasing
    virtual uint8_t findFreeSlot();
    virtual void freeSlot(uint8_t slotIndex);
    // Stops what the slot holds, also if it has ended already, and gives it back to its pool.
    void releaseSlot(uint8_t slotIndex);
    
    // Pool management methods
    virtual uint8_t findFreePoolInstance(AnimationType type);
    virtual NeoAnimation* getPoolInstance(AnimationType type, uint8_t poolIndex);
    virtual void returnToPool(AnimationType type, uint8_t poolIndex);
};

#endif // NEOCONTROLLER_H