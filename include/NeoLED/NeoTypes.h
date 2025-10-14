#ifndef NEOTYPES_H
#define NEOTYPES_H

enum class AnimationType {
    None,
    ColorTransitionAnimation,
    Wave
};

namespace JsonKeys {
    namespace Color {
        static constexpr auto RED = "r";
        static constexpr auto GREEN = "g";
        static constexpr auto BLUE = "b";
    }
    
    namespace Animation {
        namespace ColorTransition {
            static constexpr auto START_COLOR = "startColor";
            static constexpr auto END_COLOR = "endColor";
        }
        
        namespace Wave {
            static constexpr auto COLOR = "color";
            static constexpr auto LENGTH = "length";
        }
    }
}

#endif // NEOTYPES_H
