#ifndef SWEEPREVEALANIMATION_H
#define SWEEPREVEALANIMATION_H

#include "NeoLED/Animations/RevealAnimation.h"

// LEDs fade in one after another from the first LED to the last; fades overlap, so a soft
// front moves along the strip. JSON: "duration" (s, default 2.5), "fade" (s per LED, default 0.8).
class SweepRevealAnimation : public RevealAnimation {
public:
    static constexpr float DEFAULT_FADE = 0.8f;

    SweepRevealAnimation();
    virtual ~SweepRevealAnimation();

    virtual void updateAnimation(NeoBuffer& outBuffer) override;
    virtual void setData(JsonDocument& data) override;

    float getFade() const { return fade; }
    // Second at which LED `index` starts fading in (never decreases along the strip).
    float startTime(uint16_t index) const;

private:
    float fade;
};

#endif // SWEEPREVEALANIMATION_H
