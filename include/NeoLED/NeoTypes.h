#ifndef NEOTYPES_H
#define NEOTYPES_H

enum class AnimationType {
    None,
    ColorTransitionAnimation,
    Wave,
    ColorFill,
    Twinkle
};

enum class NeoBlendMode {
    ADDITIVE,   // Colors are added together and clamped per channel
    MULTIPLY    // Colors are multiplied per channel using 8-bit integer math
};

namespace JsonKeys {

    namespace AnimationController {
        static constexpr auto ANIMATION_TYPE = "animationType";
        static constexpr auto ANIMATION_ID = "animationId";
    }
    
    namespace Color {
        static constexpr auto RED = "r";
        static constexpr auto GREEN = "g";
        static constexpr auto BLUE = "b";
    }
    
    namespace Animation {
        namespace Controls {
            static constexpr auto PLAY_RATE = "playRate";
            static constexpr auto LOOP = "loop";
            static constexpr auto REVERSE = "reverse";
            static constexpr auto BLEND_MODE = "blendMode";
        }
        
        namespace ColorTransition {
            static constexpr auto START_COLOR = "startColor";
            static constexpr auto END_COLOR = "endColor";
        }
        
        namespace Wave {
            static constexpr auto COLOR = "color";
            static constexpr auto LENGTH = "length";
        }
        
        namespace ColorFill {
            static constexpr auto COLORS = "colors";
        }
        
        namespace Twinkle {
            static constexpr auto COLORS = "colors";
            static constexpr auto MIN_INTERVAL = "minInterval";
            static constexpr auto MAX_INTERVAL = "maxInterval";
        }
    }
}

namespace BlendModeStrings {
    static constexpr auto ADDITIVE = "additive";
    static constexpr auto MULTIPLY = "multiply";
}

#endif // NEOTYPES_H
