#ifndef TWINKLEANIMATION_H
#define TWINKLEANIMATION_H

#include "NeoLED/Animations/ColorFillAnimation.h"
#include <cfloat>

class TwinkleAnimation : public ColorFillAnimation {
public:
    TwinkleAnimation();
    virtual ~TwinkleAnimation();

    virtual void begin() override;
    virtual void updateAnimation(NeoBuffer& outBuffer) override;
    virtual void finish(NeoBuffer& outBuffer) override;
    virtual void setData(JsonDocument& data) override;

private:
    static constexpr float DEFAULT_MIN_INTERVAL = 1.0f;
    static constexpr float DEFAULT_MAX_INTERVAL = 3.0f;
    
    float minInterval;
    float maxInterval;
    
    float getPixelInterval(uint16_t pixelIndex);
    float getPixelPhaseOffset(uint16_t pixelIndex);
    float computeFadeAlpha(uint16_t pixelIndex, float currentTime);
};

#endif // TWINKLEANIMATION_H

