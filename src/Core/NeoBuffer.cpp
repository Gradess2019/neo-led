#include "NeoLED/Core/NeoBuffer.h"

NeoBuffer::NeoBuffer() : pixelCount(0), isInitialized(false) {
    // Initialize buffer to black
    for (uint16_t i = 0; i < NEO_MAX_PIXELS; i++) {
        colorBuffer[i] = 0;
    }
}

NeoBuffer::~NeoBuffer() {
    // Nothing to clean up
}

void NeoBuffer::begin(uint16_t pixelCount) {
    if (pixelCount > NEO_MAX_PIXELS) {
        pixelCount = NEO_MAX_PIXELS;
    }
    this->pixelCount = pixelCount;
    isInitialized = true;
    clear();
}

void NeoBuffer::setSize(uint16_t pixelCount) {
    if (pixelCount > NEO_MAX_PIXELS) {
        pixelCount = NEO_MAX_PIXELS;
    }
    this->pixelCount = pixelCount;
}

void NeoBuffer::clear() {
    for (uint16_t i = 0; i < pixelCount; i++) {
        colorBuffer[i] = 0;
    }
}

void NeoBuffer::setPixel(uint16_t index, uint32_t color) {
    if (index < pixelCount && isInitialized) {
        colorBuffer[index] = color;
    }
}

uint32_t NeoBuffer::getPixel(uint16_t index) const {
    if (index < pixelCount && isInitialized) {
        return colorBuffer[index];
    }
    return 0;
}

void NeoBuffer::copyFrom(const NeoBuffer& other) {
    if (!isInitialized || !other.isInitialized) {
        return;
    }
    
    uint16_t copyCount = (pixelCount < other.pixelCount) ? pixelCount : other.pixelCount;
    for (uint16_t i = 0; i < copyCount; i++) {
        colorBuffer[i] = other.colorBuffer[i];
    }
}
