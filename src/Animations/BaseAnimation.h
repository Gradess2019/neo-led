#ifndef BASEANIMATION_H
#define BASEANIMATION_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

class BaseAnimation {
public:
    BaseAnimation();
    virtual ~BaseAnimation();

    virtual void begin();
    virtual void update(Adafruit_NeoPixel& strip, float currentTime);
    virtual void finish(Adafruit_NeoPixel& strip);

    float getLength() const { return length; }

protected:
    BaseAnimation(float length);

protected:
    bool isInitialized;
    const float length;
};

#endif // BASEANIMATION_H
