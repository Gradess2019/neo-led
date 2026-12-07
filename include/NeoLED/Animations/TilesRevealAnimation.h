#ifndef TILESREVEALANIMATION_H
#define TILESREVEALANIMATION_H

#include "NeoLED/Animations/RevealAnimation.h"
#include "NeoLED/NeoConstants.h"

// The strip is split into tiles of `tileSize` consecutive LEDs; each tile fades in as one
// unit, tiles start in a random order spread over the duration, fades overlap.
// JSON: "duration" (s, default 2.5), "fade" (s per tile, default 0.9), "tileSize" (LEDs,
// default 5), "jitter" (0..1, how far starts stray from an even spread, default 0.5),
// "seed" (0 = hardware RNG, default 0; same non-zero seed = same order).
class TilesRevealAnimation : public RevealAnimation {
public:
    static constexpr float DEFAULT_FADE = 0.9f;
    static constexpr uint16_t DEFAULT_TILE_SIZE = 5;
    static constexpr float DEFAULT_JITTER = 0.5f;

    TilesRevealAnimation();
    virtual ~TilesRevealAnimation();

    virtual void updateAnimation(NeoBuffer& outBuffer) override;
    virtual void setData(JsonDocument& data) override;

    uint16_t getTileSize() const { return tileSize; }
    uint16_t getTileCount() const { return tileCount; }
    float tileStartTime(uint16_t tile) const;

private:
    float fade;
    uint16_t tileSize;
    float jitter;
    uint32_t seed;
    uint16_t tileCount;
    uint16_t tileStartMs[NEO_MAX_PIXELS];  // worst case tileSize 1

    void buildStartTable();
};

#endif // TILESREVEALANIMATION_H
