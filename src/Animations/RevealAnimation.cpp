#include "NeoLED/Animations/RevealAnimation.h"
#include "NeoLED/NeoTypes.h"
#include <cfloat>

RevealAnimation::RevealAnimation() : NeoAnimation(FLT_MAX), duration(DEFAULT_DURATION) {
}

RevealAnimation::~RevealAnimation() {
}

void RevealAnimation::render(float deltaTime, NeoBuffer& outBuffer) {
    if (!isInitialized || !isActive) return;

    // Own end check: NeoAnimation::length is const, the reveal length comes from JSON.
    float next = currentTime + (deltaTime / 1000.0f) * playRate;
    if (next >= duration) {
        currentTime = duration;
        finish(outBuffer);
        reset();  // inactive -> controller frees the slot next frame
        return;
    }
    currentTime = next;
    updateAnimation(outBuffer);
}

void RevealAnimation::finish(NeoBuffer& outBuffer) {
    if (!isInitialized) return;
    for (uint16_t i = 0; i < pixelCount; i++) {
        outBuffer.setPixel(i, 0xFFFFFF);
    }
}

void RevealAnimation::setData(JsonDocument& data) {
    NeoAnimation::setData(data);
    // Reveals are one-shot and run forward from the start (setLoop/setReverse are no-ops).
    loopEnabled = false;
    reverseEnabled = false;
    if (playRate <= 0.0f) playRate = 1.0f;  // a stopped reveal would leave the strip dark

    duration = DEFAULT_DURATION;
    if (data.containsKey(JsonKeys::Animation::Reveal::DURATION)) {
        duration = data[JsonKeys::Animation::Reveal::DURATION].as<float>();
    }
    if (duration < MIN_DURATION) duration = MIN_DURATION;
    if (duration > MAX_DURATION) duration = MAX_DURATION;
}

float RevealAnimation::ease(float p) {
    if (p <= 0.0f) return 0.0f;
    if (p >= 1.0f) return 1.0f;
    return p * p * (3.0f - 2.0f * p);
}

float RevealAnimation::level(float t, float start, float fade) {
    if (fade <= 0.0f) return t >= start ? 1.0f : 0.0f;
    return ease((t - start) / fade);
}

uint32_t RevealAnimation::maskColor(float level) {
    uint8_t v = (uint8_t)(level * 255.0f + 0.5f);
    return ((uint32_t)v << 16) | ((uint32_t)v << 8) | v;
}
