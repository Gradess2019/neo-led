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
};

#endif // NEOCORRECTION_H
