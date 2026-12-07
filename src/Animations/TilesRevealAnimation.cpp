#include "NeoLED/Animations/TilesRevealAnimation.h"
#include "NeoLED/NeoTypes.h"
#ifdef ESP_PLATFORM
#include <esp_random.h>
#endif

namespace {

// Small xorshift32 RNG: repeatable for a given seed, no global state touched.
uint32_t nextRandom(uint32_t& state) {
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

float nextUnit(uint32_t& state) {  // [0, 1)
    return (nextRandom(state) >> 8) * (1.0f / 16777216.0f);
}

uint32_t hardwareSeed() {
#ifdef ESP_PLATFORM
    return esp_random();
#else
    return (uint32_t)random(1, 0x7FFFFFFF);
#endif
}

}  // namespace

TilesRevealAnimation::TilesRevealAnimation()
    : fade(DEFAULT_FADE), tileSize(DEFAULT_TILE_SIZE), jitter(DEFAULT_JITTER), seed(0), tileCount(0) {
    for (uint16_t i = 0; i < NEO_MAX_PIXELS; i++) tileStartMs[i] = 0;
}

TilesRevealAnimation::~TilesRevealAnimation() {
}

float TilesRevealAnimation::tileStartTime(uint16_t tile) const {
    if (tile >= tileCount) return 0.0f;
    return tileStartMs[tile] / 1000.0f;
}

void TilesRevealAnimation::buildStartTable() {
    tileCount = (pixelCount + tileSize - 1) / tileSize;
    if (tileCount > NEO_MAX_PIXELS) tileCount = NEO_MAX_PIXELS;
    if (tileCount == 0) return;

    uint32_t state = seed != 0 ? seed : hardwareSeed();
    if (state == 0) state = 0x9E3779B9u;  // xorshift must not start at 0

    // Even start slots over [0, span]; the last slot ends exactly at `duration`.
    const float span = duration - fade;
    const float step = tileCount > 1 ? span / (float)(tileCount - 1) : 0.0f;
    for (uint16_t k = 0; k < tileCount; k++) {
        float start = step * k + (nextUnit(state) - 0.5f) * jitter * step;
        if (start < 0.0f) start = 0.0f;
        if (start > span) start = span;
        tileStartMs[k] = (uint16_t)(start * 1000.0f + 0.5f);
    }
    // Fisher-Yates: hand the slots to tiles in random order.
    for (uint16_t k = tileCount - 1; k > 0; k--) {
        uint16_t j = nextRandom(state) % (k + 1);
        uint16_t tmp = tileStartMs[k];
        tileStartMs[k] = tileStartMs[j];
        tileStartMs[j] = tmp;
    }
}

void TilesRevealAnimation::updateAnimation(NeoBuffer& outBuffer) {
    if (!isInitialized) return;
    for (uint16_t k = 0; k < tileCount; k++) {
        uint32_t color = maskColor(level(currentTime, tileStartTime(k), fade));
        uint16_t first = k * tileSize;
        for (uint16_t i = first; i < first + tileSize && i < pixelCount; i++) {
            outBuffer.setPixel(i, color);  // whole tile shares one level
        }
    }
}

void TilesRevealAnimation::setData(JsonDocument& data) {
    RevealAnimation::setData(data);
    using namespace JsonKeys::Animation;

    fade = data.containsKey(TilesReveal::FADE) ? data[TilesReveal::FADE].as<float>() : DEFAULT_FADE;
    if (fade < 0.0f) fade = 0.0f;
    if (fade > duration) fade = duration;

    tileSize = data.containsKey(TilesReveal::TILE_SIZE) ? data[TilesReveal::TILE_SIZE].as<uint16_t>()
                                                        : DEFAULT_TILE_SIZE;
    if (tileSize == 0) tileSize = 1;

    jitter = data.containsKey(TilesReveal::JITTER) ? data[TilesReveal::JITTER].as<float>() : DEFAULT_JITTER;
    if (jitter < 0.0f) jitter = 0.0f;
    if (jitter > 1.0f) jitter = 1.0f;

    seed = data.containsKey(TilesReveal::SEED) ? data[TilesReveal::SEED].as<uint32_t>() : 0;

    buildStartTable();
}
