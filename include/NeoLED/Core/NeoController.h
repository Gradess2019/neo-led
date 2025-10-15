#ifndef NEOCONTROLLER_H
#define NEOCONTROLLER_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "NeoLED/Animations/BaseAnimation.h"
#include "NeoLED/Animations/ColorTransitionAnimation.h"
#include "NeoLED/Animations/WaveAnimation.h"
#include "NeoLED/NeoTypes.h"

class NeoController {
public:
    NeoController(uint16_t numPixels, uint8_t pin, neoPixelType type = NEO_GRB + NEO_KHZ800);
    virtual ~NeoController();

    virtual void begin();
    virtual void update(float deltaTime);

    virtual void setAnimation(AnimationType type);
    virtual void setPlayRate(float rate);
    virtual void setLoop(bool loop);
    virtual void setReverse(bool reverse);
    virtual void play();
    virtual void pause();
    virtual void stop();
    virtual void finish();
    
    // Strip configuration methods
    virtual void setPin(uint8_t pin);
    virtual void updateType(neoPixelType type);
    virtual void updateLength(uint16_t numPixels);
    
    // Animation configuration methods
    virtual void setAnimationData(JsonDocument& data);

    AnimationType getCurrentAnimationType() const { return currentAnimationType; }
    float getPlayRate() const { return playRate; }
    bool isPlaying() const { return isActive; }
    float getCurrentTime() const { return currentTime; }
    bool isLooping() const { return loopEnabled; }
    bool isReversed() const { return reverseEnabled; }

protected:
    Adafruit_NeoPixel strip;
    BaseAnimation* currentAnimation;
    AnimationType currentAnimationType;
    float currentTime;
    float playRate;
    bool isActive;
    bool isInitialized;
    bool loopEnabled;
    bool reverseEnabled;
    unsigned long lastUpdateTime;
    
    // Static animation objects - no dynamic allocation
    ColorTransitionAnimation colorTransitionAnim;
    WaveAnimation waveAnim;
    
    virtual void setCurrentAnimation(AnimationType type);
};

#endif // NEOCONTROLLER_H
