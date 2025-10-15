#ifndef NEOANIMATION_H
#define NEOANIMATION_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <ArduinoJson.h>

class NeoAnimation {
public:
    NeoAnimation();
    virtual ~NeoAnimation();

    virtual void begin();
    virtual void update(Adafruit_NeoPixel& strip, float deltaTime);
    virtual void finish(Adafruit_NeoPixel& strip);
    virtual void setData(JsonDocument& data);

    // Pure virtual method for derived classes to implement
    virtual void updateAnimation(Adafruit_NeoPixel& strip) = 0;

    // Timing and control methods
    virtual void setPlayRate(float rate);
    virtual void setLoop(bool loop);
    virtual void setReverse(bool reverse);
    virtual void play();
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
};

#endif // NEOANIMATION_H
