#ifndef COLORTRANSITIONANIMATION_H
#define COLORTRANSITIONANIMATION_H

#include "NeoLED/Animations/NeoAnimation.h"

class ColorTransitionAnimation : public NeoAnimation {
public:
    ColorTransitionAnimation();
    virtual ~ColorTransitionAnimation();

    virtual void begin() override;
    virtual void updateAnimation(NeoBuffer& outBuffer) override;
    virtual void finish(NeoBuffer& outBuffer) override;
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