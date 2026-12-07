#ifndef REVEALANIMATION_H
#define REVEALANIMATION_H

#include "NeoLED/Animations/NeoAnimation.h"

// Base for one-shot "reveal" animations (SweepReveal, TilesReveal, SunriseReveal).
//
// A reveal draws a brightness mask: black = hidden, white = fully shown. Play it with blend
// mode MULTIPLY on top of a steady base layer (e.g. ColorFill white): the strip shows the
// base through the mask, and when the reveal ends (mask all white) only the base remains,
// with no gap frame. Common JSON key: "duration" (seconds until fully revealed).
// Reveals are one-shot: loop and reverse are ignored.
class RevealAnimation : public NeoAnimation {
public:
    static constexpr float DEFAULT_DURATION = 2.5f;
    static constexpr float MIN_DURATION = 0.05f;

    RevealAnimation();
    virtual ~RevealAnimation();

    virtual void render(float deltaTime, NeoBuffer& outBuffer) override;
    virtual void finish(NeoBuffer& outBuffer) override;
    virtual void setData(JsonDocument& data) override;

    float getDuration() const { return duration; }

    // Cubic ease-in-out (smoothstep), p clamped to [0, 1].
    static float ease(float p);
    // Eased fade level at time t for a fade starting at `start` lasting `fade` seconds.
    static float level(float t, float start, float fade);
    // Gray mask color for a level in [0, 1].
    static uint32_t maskColor(float level);

protected:
    float duration;
};

#endif // REVEALANIMATION_H
