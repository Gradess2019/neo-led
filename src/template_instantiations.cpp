// This file explicitly instantiates all template classes for the MAX_PIXELS=256 configuration

// Include all implementation files
#include "NeoLED/Core/NeoBuffer.h"
#include "NeoLED/Core/NeoMixer.h"
#include "NeoLED/Core/NeoAnimationHandle.h"
#include "NeoLED/Core/NeoController.h"
#include "NeoLED/Core/NeoLoop.h"
#include "NeoLED/Animations/NeoAnimation.h"
#include "NeoLED/Animations/ColorTransitionAnimation.h"
#include "NeoLED/Animations/WaveAnimation.h"

// Now include the implementation files that have template code
#include "Animations/NeoAnimation.cpp"
#include "Animations/ColorTransitionAnimation.cpp"
#include "Animations/WaveAnimation.cpp"
#include "Core/NeoController.cpp"
#include "Core/NeoLoop.cpp"

// Explicit instantiations for MAX_PIXELS = 256
template class NeoBuffer<256>;
template class NeoMixer<256>;
template class NeoAnimation<256>;
template class ColorTransitionAnimation<256>;
template class WaveAnimation<256>;
template class NeoController<256>;
template class NeoLoop<256>;
