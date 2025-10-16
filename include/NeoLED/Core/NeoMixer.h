#ifndef NEOMIXER_H
#define NEOMIXER_H

#include <Arduino.h>
#include "NeoLED/Core/NeoBuffer.h"
#include "NeoLED/Core/NeoBlendMode.h"

template<uint16_t MAX_PIXELS>
class NeoMixer {
public:
    NeoMixer();
    virtual ~NeoMixer();

    void begin(uint16_t pixelCount);
    void startFrame();
    void compose(NeoBuffer<MAX_PIXELS>& scratchBuffer, NeoBlendMode blendMode);
    NeoBuffer<MAX_PIXELS>& getFinalBuffer();
    const NeoBuffer<MAX_PIXELS>& getFinalBuffer() const;

private:
    NeoBuffer<MAX_PIXELS> accumulationBuffer;
    bool isFirstLayer;
    bool isInitialized;
    
    // Helper methods for blending
    uint32_t blendAdditive(uint32_t baseColor, uint32_t blendColor);
    uint32_t blendMultiply(uint32_t baseColor, uint32_t blendColor);
};

// Template implementation
template<uint16_t MAX_PIXELS>
NeoMixer<MAX_PIXELS>::NeoMixer() : isFirstLayer(true), isInitialized(false) {
}

template<uint16_t MAX_PIXELS>
NeoMixer<MAX_PIXELS>::~NeoMixer() {
    // Nothing to clean up
}

template<uint16_t MAX_PIXELS>
void NeoMixer<MAX_PIXELS>::begin(uint16_t pixelCount) {
    accumulationBuffer.begin(pixelCount);
    isInitialized = true;
}

template<uint16_t MAX_PIXELS>
void NeoMixer<MAX_PIXELS>::startFrame() {
    if (!isInitialized) return;
    
    accumulationBuffer.clear();
    isFirstLayer = true;
}

template<uint16_t MAX_PIXELS>
void NeoMixer<MAX_PIXELS>::compose(NeoBuffer<MAX_PIXELS>& scratchBuffer, NeoBlendMode blendMode) {
    if (!isInitialized) return;
    
    uint16_t pixelCount = accumulationBuffer.getPixelCount();
    
    if (isFirstLayer) {
        // First layer seeds the accumulation buffer (copy)
        accumulationBuffer.copyFrom(scratchBuffer);
        isFirstLayer = false;
    } else {
        // Subsequent layers blend into the accumulation buffer
        for (uint16_t i = 0; i < pixelCount; i++) {
            uint32_t baseColor = accumulationBuffer.getPixel(i);
            uint32_t blendColor = scratchBuffer.getPixel(i);
            
            uint32_t resultColor;
            switch (blendMode) {
                case NeoBlendMode::ADDITIVE:
                    resultColor = blendAdditive(baseColor, blendColor);
                    break;
                case NeoBlendMode::MULTIPLY:
                    resultColor = blendMultiply(baseColor, blendColor);
                    break;
                default:
                    resultColor = baseColor; // Fallback to base color
                    break;
            }
            
            accumulationBuffer.setPixel(i, resultColor);
        }
    }
}

template<uint16_t MAX_PIXELS>
NeoBuffer<MAX_PIXELS>& NeoMixer<MAX_PIXELS>::getFinalBuffer() {
    return accumulationBuffer;
}

template<uint16_t MAX_PIXELS>
const NeoBuffer<MAX_PIXELS>& NeoMixer<MAX_PIXELS>::getFinalBuffer() const {
    return accumulationBuffer;
}

template<uint16_t MAX_PIXELS>
uint32_t NeoMixer<MAX_PIXELS>::blendAdditive(uint32_t baseColor, uint32_t blendColor) {
    // Extract RGB components (Adafruit_NeoPixel format: 0x00RRGGBB)
    uint8_t baseR = (baseColor >> 16) & 0xFF;
    uint8_t baseG = (baseColor >> 8) & 0xFF;
    uint8_t baseB = baseColor & 0xFF;
    
    uint8_t blendR = (blendColor >> 16) & 0xFF;
    uint8_t blendG = (blendColor >> 8) & 0xFF;
    uint8_t blendB = blendColor & 0xFF;
    
    // Add and clamp to 255
    uint8_t resultR = (baseR + blendR > 255) ? 255 : (baseR + blendR);
    uint8_t resultG = (baseG + blendG > 255) ? 255 : (baseG + blendG);
    uint8_t resultB = (baseB + blendB > 255) ? 255 : (baseB + blendB);
    
    return (resultR << 16) | (resultG << 8) | resultB;
}

template<uint16_t MAX_PIXELS>
uint32_t NeoMixer<MAX_PIXELS>::blendMultiply(uint32_t baseColor, uint32_t blendColor) {
    // Extract RGB components (Adafruit_NeoPixel format: 0x00RRGGBB)
    uint8_t baseR = (baseColor >> 16) & 0xFF;
    uint8_t baseG = (baseColor >> 8) & 0xFF;
    uint8_t baseB = baseColor & 0xFF;
    
    uint8_t blendR = (blendColor >> 16) & 0xFF;
    uint8_t blendG = (blendColor >> 8) & 0xFF;
    uint8_t blendB = blendColor & 0xFF;
    
    // Multiply using 8-bit integer math: (a * b) / 255
    uint8_t resultR = (uint16_t(baseR) * blendR) / 255;
    uint8_t resultG = (uint16_t(baseG) * blendG) / 255;
    uint8_t resultB = (uint16_t(baseB) * blendB) / 255;
    
    return (resultR << 16) | (resultG << 8) | resultB;
}

#endif // NEOMIXER_H
