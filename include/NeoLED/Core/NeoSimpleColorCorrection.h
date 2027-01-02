#ifndef NEOSIMPLECOLORCORRECTION_H
#define NEOSIMPLECOLORCORRECTION_H

#include "NeoColorCorrection.h"
#include <Adafruit_NeoPixel.h>

class NeoSimpleColorCorrection : public NeoColorCorrection {
public:
    /**
     * Constructor for simple color correction
     * @param rCorrection Red correction value (0-255, where 255 = no correction)
     * @param gCorrection Green correction value (0-255, where 255 = no correction)
     * @param bCorrection Blue correction value (0-255, where 255 = no correction)
     */
    NeoSimpleColorCorrection(uint8_t rCorrection, uint8_t gCorrection, uint8_t bCorrection);
    
    /**
     * Corrects a color using the configured correction values
     * @param color The input color in 32-bit RGB format
     * @return The corrected color with gamma correction applied
     */
    virtual uint32_t correctColor(uint32_t color) override;
    virtual uint32_t correctColor(uint32_t color, float level) override;

private:
    uint8_t rCorrection;
    uint8_t gCorrection;
    uint8_t bCorrection;
    uint16_t gamma[256];  // the same curve as gamma32(), 65535 = full power
};

#endif // NEOSIMPLECOLORCORRECTION_H
