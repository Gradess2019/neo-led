#ifndef NEOMIXER_H
#define NEOMIXER_H

#include <Arduino.h>
#include "NeoLED/Core/NeoBuffer.h"
#include "NeoLED/Core/NeoBlendMode.h"

class NeoMixer {
public:
    NeoMixer();
    virtual ~NeoMixer();

    void begin(uint16_t pixelCount);
    void startFrame();
    void compose(NeoBuffer& scratchBuffer, NeoBlendMode blendMode);
    NeoBuffer& getFinalBuffer();
    const NeoBuffer& getFinalBuffer() const;

private:
    NeoBuffer accumulationBuffer;
    bool isFirstLayer;
    bool isInitialized;
    
    // Helper methods for blending
    uint32_t blendAdditive(uint32_t baseColor, uint32_t blendColor);
    uint32_t blendMultiply(uint32_t baseColor, uint32_t blendColor);
};

#endif // NEOMIXER_H
