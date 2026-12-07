#ifndef NEOLED_H
#define NEOLED_H

// Main NeoLED library header
// This file includes all the necessary headers for using the NeoLED library

// Constants
#include "NeoLED/NeoConstants.h"

// Core classes
#include "NeoLED/Core/NeoController.h"
#include "NeoLED/Core/NeoLoop.h"
#include "NeoLED/Core/NeoMixer.h"
#include "NeoLED/Core/NeoBuffer.h"
#include "NeoLED/Core/NeoBlendMode.h"
#include "NeoLED/Core/NeoAnimationHandle.h"
#include "NeoLED/Core/NeoColorCorrection.h"
#include "NeoLED/Core/NeoSimpleColorCorrection.h"
#include "NeoLED/NeoUtils.h"

// Animation classes
#include "NeoLED/Animations/NeoAnimation.h"
#include "NeoLED/Animations/ColorTransitionAnimation.h"
#include "NeoLED/Animations/WaveAnimation.h"
#include "NeoLED/Animations/ColorFillAnimation.h"
#include "NeoLED/Animations/TwinkleAnimation.h"
#include "NeoLED/Animations/RevealAnimation.h"
#include "NeoLED/Animations/SweepRevealAnimation.h"
#include "NeoLED/Animations/TilesRevealAnimation.h"
#include "NeoLED/Animations/SunriseRevealAnimation.h"

// Communication classes
#include "NeoLED/Communication/NeoJsonBus.h"

// Types and constants
#include "NeoLED/NeoTypes.h"

#endif // NEOLED_H
