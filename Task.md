# Animation blending architecture
This document outlines the high-level architecture for an animation blending system designed to manage and blend multiple animations on an LED strip using NeoPixel technology.

## Primary Components
### NeoLoop (Exists, needs modifications)
High-level class for calculating delta time and NeoController updates.

It has:
- NeoController instances - Representing individual animation players.

It can:
- begin() - Initializes the NeoLoop instance.
- update() - Calculates delta time and updates all registered NeoController instances.
- registerController(NeoController*) - Registers a NeoController instance to be updated.

### NeoController (Exists, needs modifications)
Class that represent a "player" for animation system.

It has:
- NeoPixel instance - Represents the LED strip being controlled.
- Active NeoAnimation instances (fixed-size pool) - Currently playing animations, stored without dynamic memory allocation.
- NeoMixer instance - Handles blending of multiple animations.
- NeoAnimationHandle table - Lightweight handles for addressing individual active animations.

It can:
- begin() - Initializes the NeoController instance.
- update(deltaTime) - Updates the NeoController state based on delta time. For each active NeoAnimation, calls render and forwards the produced frame to NeoMixer. After composition, writes the final buffer to the strip.
- play(AnimationType, AnimationData) -> NeoAnimationHandle - Starts playing a specified animation and returns a handle identifying that animation instance.
- stop(NeoAnimationHandle) - Stops a specific active animation immediately.
- stopAll() - Stops all active animations.

Notes:
- The first active animation of a frame seeds the accumulation buffer; subsequent animations blend on top (see NeoMixer).

### NeoMixer (New component)
Handles blending of multiple NeoAnimation instances.

It has:
- An accumulation color buffer - Stores the intermediate and final blended result for the current frame. The mixer does not own a scratch buffer; scratchBuffer is provided by NeoController per animation.

It can:
- begin(pixelCount) - Initializes internal buffers for a given number of pixels (no dynamic allocation).
- startFrame() - Clears the accumulation buffer and prepares for composition.
- compose(NeoBuffer& scratchBuffer, NeoBlendMode blendMode) - Blends the scratchBuffer into the accumulation buffer using the specified blend mode. The first composed layer seeds the accumulation buffer; subsequent layers blend into it.
- getFinalBuffer() - Returns (or exposes) the accumulation buffer for output to the LED strip.

### NeoAnimation (Exists, needs modifications)
Represents an individual animation.

It has:
- AnimationType - Type of animation (e.g., fade, chase).
- [Animation Data] - Parameters specific to the animation type (e.g., colors, speed). Depends on the animation itself, and represented by a set of variables in the class.
- length - Duration of the animation.
- playRate - Speed multiplier for the animation.
- elapsedTime - Time since the animation started.
- loopEnabled - Whether the animation should loop.
- reverseEnabled - Whether the animation should play in reverse.
- active - Whether the animation is currently active.
- blendMode - Enum that specifies how this animation blends with others (see NeoBlendMode).
- pixelCount - Number of pixels in the LED strip (set during begin).

It can:
- begin() - Initializes the NeoAnimation instance for the given strip length.
- play(pixelCount, AnimationData) - Configures and starts the animation with the provided parameters.
- render(deltaTime, NeoBuffer& outBuffer) - Updates the animation state based on delta time and writes the current color buffer for the animation into outBuffer.
- finish() - Marks the animation as finished and ensures final state is rendered.

### NeoAnimationHandle (New component)
Lightweight identifier for an active NeoAnimation instance within a fixed-size pool.

It has:
- slotIndex - Index into the fixed-size pool of active animations.
- generation - Monotonic counter incremented on allocation to prevent stale handle reuse.

It can:
- isValid() - Optional helper to validate a handle against the current generation table.

### NeoBuffer (New component)
Utility class for managing color buffers.

It has:
- colorBuffer - Array representing the color state of each pixel (fixed capacity, no dynamic allocation).

It can:
- begin(pixelCount) - Initializes the color buffer for a given number of pixels (without dynamic memory allocation).
- setSize(pixelCount) - Updates the logical size used within the fixed-capacity buffer (without dynamic memory allocation).
- clear() - Resets the color buffer to default state.
- setPixel(index, color) - Sets the color of a specific pixel.
- getPixel(index) - Retrieves the color of a specific pixel.
- copyFrom(const NeoBuffer&) - Copies another buffer of equal size (used to seed the accumulation buffer).

### NeoBlendMode (New component)
Enum defining different blending modes for animations (V1):

- ADDITIVE - Colors are added together and clamped per channel.
- MULTIPLY - Colors are multiplied per channel using 8-bit integer math.

Notes:
- In each frame, the first animation seeds the accumulation buffer (copy). Subsequent animations blend using the selected mode. This avoids unintended dark results with MULTIPLY on a black background.

### NeoPixel (Exists, no changes needed)
Wrapper class for controlling the physical LED strip. Made by Adafruit. Nothing to add or change here.
