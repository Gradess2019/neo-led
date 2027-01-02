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

// Set one to 0 to leave that animation out of the firmware. Playing it then returns an invalid handle.
#ifndef NEO_COLOR_TRANSITION
#define NEO_COLOR_TRANSITION 1
#endif
#ifndef NEO_WAVE
#define NEO_WAVE 1
#endif
#ifndef NEO_TWINKLE
#define NEO_TWINKLE 1
#endif

#endif // NEOCONSTANTS_H
