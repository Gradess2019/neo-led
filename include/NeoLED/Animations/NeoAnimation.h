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
    virtual void update(Adafruit_NeoPixel& strip, float currentTime);
    virtual void finish(Adafruit_NeoPixel& strip);
    virtual void setData(JsonDocument& data);

    float getLength() const { return length; }

protected:
    NeoAnimation(float length);

protected:
    bool isInitialized;
    const float length;
};

#endif // NEOANIMATION_H
