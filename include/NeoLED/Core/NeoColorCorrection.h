#ifndef NEOCORRECTION_H
#define NEOCORRECTION_H

#include <Arduino.h>

class NeoColorCorrection {
public:
    virtual ~NeoColorCorrection() = default;
    
    /**
     * Corrects a color value
     * @param color The input color in 32-bit RGB format
     * @return The corrected color in 32-bit RGB format
     */
    virtual uint32_t correctColor(uint32_t color) = 0;

    /**
     * Corrects a color and dims it. Override it to round only once: dimming an already rounded
     * color turns low levels black.
     * @param level 0 = dark, 1 = same as correctColor(color)
     */
    virtual uint32_t correctColor(uint32_t color, float level) {
        const uint32_t full = correctColor(color);
        if (level >= 1.0f) return full;
        uint32_t out = 0;
        for (int shift = 0; shift <= 16; shift += 8) {
            out |= (uint32_t)(((full >> shift) & 0xFF) * level + 0.5f) << shift;
        }
        return out;
    }
};

#endif // NEOCORRECTION_H
