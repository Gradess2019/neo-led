#ifndef COLORTRANSITIONANIMATION_H
#define COLORTRANSITIONANIMATION_H

#include "NeoLED/Animations/BaseAnimation.h"

class ColorTransitionAnimation : public BaseAnimation {
public:
    ColorTransitionAnimation();
    virtual ~ColorTransitionAnimation();

    virtual void begin() override;
    virtual void update(Adafruit_NeoPixel& strip, float currentTime) override;
    virtual void finish(Adafruit_NeoPixel& strip) override;
    virtual void setData(JsonDocument& data) override;

    void setStartColor(uint32_t color) { startColor = color; }
    void setEndColor(uint32_t color) { endColor = color; }
    uint32_t getStartColor() const { return startColor; }
    uint32_t getEndColor() const { return endColor; }

private:
    uint32_t startColor;
    uint32_t endColor;
};

#endif // COLORTRANSITIONANIMATION_H
