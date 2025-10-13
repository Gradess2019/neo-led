#ifndef NEOTYPES_H
#define NEOTYPES_H

enum class AnimationType {
    None,
    ColorTransitionAnimation
};

namespace AnimationJsonKeys {
    namespace ColorKeys {
        static constexpr auto RED = "r";
        static constexpr auto GREEN = "g";
        static constexpr auto BLUE = "b";
    }
    
    namespace ColorTransitionAnimation {
        static constexpr auto START_COLOR = "startColor";
        static constexpr auto END_COLOR = "endColor";
    }
}

#endif // NEOTYPES_H
