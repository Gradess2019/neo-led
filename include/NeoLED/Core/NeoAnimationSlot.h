#ifndef NEOANIMATIONSLOT_H
#define NEOANIMATIONSLOT_H

#include "NeoLED/Core/NeoAnimationHandle.h"
#include "NeoLED/Animations/NeoAnimation.h"

struct NeoAnimationSlot {
    NeoAnimationHandle handle;  // Embedded handle contains generation, type, poolIndex
    NeoAnimation* animation;
    
    NeoAnimationSlot() 
        : handle(), animation(nullptr) {}
    
    bool isActive() const {
        return animation != nullptr && animation->isPlaying();
    }
};

#endif // NEOANIMATIONSLOT_H
