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
    ~NeoController();

    void begin();
    void update(float deltaTime);

    void setAnimation(AnimationType type);
    void setPlayRate(float rate);
    void setLoop(bool loop);
    void setReverse(bool reverse);
    void play();
    void pause();
    void stop();
    void finish();
    
    // Strip configuration methods
    void setPin(uint8_t pin);
    void updateType(neoPixelType type);
    void updateLength(uint16_t numPixels);
    
    // Animation configuration methods
    void setAnimationData(JsonDocument& data);

    AnimationType getCurrentAnimationType() const { return currentAnimationType; }
    float getPlayRate() const { return playRate; }
    bool isPlaying() const { return isActive; }
    float getCurrentTime() const { return currentTime; }
    bool isLooping() const { return loopEnabled; }
    bool isReversed() const { return reverseEnabled; }

private:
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
    
    void setCurrentAnimation(AnimationType type);
};

#endif // NEOCONTROLLER_H
