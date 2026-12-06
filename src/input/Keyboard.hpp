#pragma once

#include "input/Key.hpp"

#include <array>
#include <cstddef>

union SDL_Event; // forward declaration: SDL headers do not leak into users of Keyboard

namespace iskra {

// Keyboard state, rebuilt from SDL events every frame.
//
// Frame protocol (called by Application):
//   1. BeginFrame()          - once, BEFORE polling events
//   2. HandleEvent(event)    - for every event from SDL_PollEvent
//   3. IsKeyDown / WasKeyPressed - from Update() and anywhere later in the frame
class Keyboard {
public:
    // Clears per-frame information ("pressed this frame"). Held keys stay held.
    void BeginFrame();

    // Feeds one SDL event. Events that are not about input are ignored.
    void HandleEvent(const SDL_Event& event);

    // True for every frame while the key is held.
    bool IsKeyDown(Key key) const;

    // True only in the single frame in which the key went from up to down.
    bool WasKeyPressed(Key key) const;

    // True only in the single frame in which the key went from down to up.
    bool WasKeyReleased(Key key) const;

private:
    struct KeyState {
        bool down = false;     // level: is the key held right now
        bool pressed = false;  // edge: went down during this frame
        bool released = false; // edge: went up during this frame
    };

    static constexpr std::size_t kKeyCount = static_cast<std::size_t>(Key::Count);
    static constexpr std::size_t Index(Key key) { return static_cast<std::size_t>(key); }

    std::array<KeyState, kKeyCount> m_keys{};
};

} // namespace iskra