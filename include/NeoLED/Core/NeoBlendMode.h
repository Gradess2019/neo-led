#ifndef NEOBLENDMODE_H
#define NEOBLENDMODE_H

enum class NeoBlendMode {
    ADDITIVE,   // Colors are added together and clamped per channel
    MULTIPLY    // Colors are multiplied per channel using 8-bit integer math
};

#endif // NEOBLENDMODE_H
