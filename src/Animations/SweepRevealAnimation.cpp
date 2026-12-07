#include "NeoLED/Animations/SweepRevealAnimation.h"
#include "NeoLED/NeoTypes.h"

SweepRevealAnimation::SweepRevealAnimation() : fade(DEFAULT_FADE) {
}

SweepRevealAnimation::~SweepRevealAnimation() {
}

float SweepRevealAnimation::startTime(uint16_t index) const {
    if (pixelCount <= 1) return 0.0f;
    float span = duration - fade;  // last LED starts here and ends exactly at `duration`
    return span * (float)index / (float)(pixelCount - 1);
}

void SweepRevealAnimation::updateAnimation(NeoBuffer& outBuffer) {
    if (!isInitialized) return;
    for (uint16_t i = 0; i < pixelCount; i++) {
        outBuffer.setPixel(i, maskColor(level(currentTime, startTime(i), fade)));
    }
}

void SweepRevealAnimation::setData(JsonDocument& data) {
    RevealAnimation::setData(data);
    fade = DEFAULT_FADE;
    if (data.containsKey(JsonKeys::Animation::SweepReveal::FADE)) {
        fade = data[JsonKeys::Animation::SweepReveal::FADE].as<float>();
    }
    if (fade < 0.0f) fade = 0.0f;
    if (fade > duration) fade = duration;
}
