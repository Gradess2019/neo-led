#ifndef SUNRISEREVEALANIMATION_H
#define SUNRISEREVEALANIMATION_H

#include "NeoLED/Animations/RevealAnimation.h"

// All LEDs together: one eased level goes through a color ramp
// off -> startColor (dim amber) -> midColor (warm white) -> endColor (white).
// The first FADE_IN_PART of the ramp fades up from off, so the start has no visible step.
// JSON: "duration" (s, default 2.5), "startColor" / "midColor" / "endColor" as {r, g, b}.
// Keep endColor white when used as a mask over a white base, so the end hands over seamlessly.
class SunriseRevealAnimation : public RevealAnimation {
public:
    static constexpr uint32_t DEFAULT_START_COLOR = 0x280C00;  // 40, 12, 0
    static constexpr uint32_t DEFAULT_MID_COLOR   = 0xFF963C;  // 255, 150, 60
    static constexpr uint32_t DEFAULT_END_COLOR   = 0xFFFFFF;
    static constexpr float FADE_IN_PART = 0.15f;  // share of the ramp spent off -> startColor

    SunriseRevealAnimation();
    virtual ~SunriseRevealAnimation();

    virtual void updateAnimation(NeoBuffer& outBuffer) override;
    virtual void finish(NeoBuffer& outBuffer) override;
    virtual void setData(JsonDocument& data) override;

    // Ramp color for an eased level in [0, 1].
    uint32_t colorAt(float level) const;

private:
    uint32_t startColor;
    uint32_t midColor;
    uint32_t endColor;
};

#endif // SUNRISEREVEALANIMATION_H
