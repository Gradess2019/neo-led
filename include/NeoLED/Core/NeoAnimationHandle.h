#ifndef NEOANIMATIONHANDLE_H
#define NEOANIMATIONHANDLE_H

#include <Arduino.h>
#include "NeoLED/NeoConstants.h"
#include "NeoLED/NeoTypes.h"

struct NeoAnimationHandle {
    uint8_t slotIndex;    // Index into the fixed-size pool of active animations
    uint16_t generation; // Monotonic counter incremented on allocation to prevent stale handle reuse
    AnimationType animationType;  // Track which animation type
    uint8_t typePoolIndex;        // Track which pool instance
    
    NeoAnimationHandle() 
        : slotIndex(0), generation(0), 
          animationType(AnimationType::None), typePoolIndex(0) {}
    
    NeoAnimationHandle(uint8_t slot, uint16_t gen, AnimationType type, uint8_t poolIdx)
        : slotIndex(slot), generation(gen), 
          animationType(type), typePoolIndex(poolIdx) {}
    
    bool isValid() const {
        return slotIndex < NEO_MAX_ANIMATIONS && generation > 0;
    }
    
    bool operator==(const NeoAnimationHandle& other) const {
        return slotIndex == other.slotIndex && generation == other.generation;
    }
    
    bool operator!=(const NeoAnimationHandle& other) const {
        return !(*this == other);
    }
    
    // Default invalid handle
    static NeoAnimationHandle invalid() {
        return {0xFF, 0, AnimationType::None, 0};
    }
};

#endif // NEOANIMATIONHANDLE_H
