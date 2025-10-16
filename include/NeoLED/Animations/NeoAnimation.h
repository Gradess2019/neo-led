#ifndef NEOANIMATION_H
#define NEOANIMATION_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <ArduinoJson.h>
#include "NeoLED/Core/NeoBuffer.h"
#include "NeoLED/Core/NeoBlendMode.h"

template<uint16_t MAX_PIXELS>
class NeoAnimation {
public:
    NeoAnimation();
    virtual ~NeoAnimation();

    virtual void begin();
    virtual void render(float deltaTime, NeoBuffer<MAX_PIXELS>& outBuffer);
    virtual void finish(NeoBuffer<MAX_PIXELS>& outBuffer);
    virtual void play(uint16_t pixelCount, JsonDocument& data);
    virtual void setData(JsonDocument& data);

    // Pure virtual method for derived classes to implement
    virtual void updateAnimation(NeoBuffer<MAX_PIXELS>& outBuffer) = 0;

    // Timing and control methods
    virtual void setPlayRate(float rate);
    virtual void setLoop(bool loop);
    virtual void setReverse(bool reverse);
    virtual void pause();
    virtual void stop();
    virtual void reset();

    // Getters
    float getLength() const { return length; }
    float getCurrentTime() const { return currentTime; }
    float getPlayRate() const { return playRate; }
    bool isPlaying() const { return isActive; }
    bool isLooping() const { return loopEnabled; }
    bool isReversed() const { return reverseEnabled; }
    NeoBlendMode getBlendMode() const { return blendMode; }
    uint16_t getPixelCount() const { return pixelCount; }

protected:
    NeoAnimation(float length);

protected:
    bool isInitialized;
    const float length;
    
    // Timing and control properties
    float currentTime;
    float playRate;
    bool isActive;
    bool loopEnabled;
    bool reverseEnabled;
    
    // New properties for blending system
    NeoBlendMode blendMode;
    uint16_t pixelCount;
};

#endif // NEOANIMATION_H
