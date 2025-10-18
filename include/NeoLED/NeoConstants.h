#ifndef NEOCONSTANTS_H
#define NEOCONSTANTS_H

#include <Arduino.h>

// NeoLED Library Constants
#ifndef NEO_MAX_PIXELS
#define NEO_MAX_PIXELS 8
#endif

#ifndef NEO_MAX_ANIMATIONS
#define NEO_MAX_ANIMATIONS 16
#endif

#ifndef NEO_POOL_SIZE_PER_TYPE
#define NEO_POOL_SIZE_PER_TYPE NEO_MAX_ANIMATIONS // 4 instances per type
#endif

#endif // NEOCONSTANTS_H
