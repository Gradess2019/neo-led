#ifndef COLORTRANSITIONANIMATION_H
#define COLORTRANSITIONANIMATION_H

#include "NeoLED/Animations/NeoAnimation.h"

template<uint16_t MAX_PIXELS>
class ColorTransitionAnimation : public NeoAnimation<MAX_PIXELS> {
public:
    ColorTransitionAnimation();
    virtual ~ColorTransitionAnimation();

    virtual void begin() override;
    virtual void updateAnimation(NeoBuffer<MAX_PIXELS>& outBuffer) override;
    virtual void finish(NeoBuffer<MAX_PIXELS>& outBuffer) override;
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
