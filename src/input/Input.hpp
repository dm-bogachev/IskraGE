#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

union SDL_Event; // forward declaration: SDL headers do not leak into users of Input

namespace iskra {

// Engine-level key identifiers. Game code, scripts and the editor will use these,
// never SDL scancodes: SDL stays an implementation detail of the input module.
// Add keys here together with a line in ToKey() in Input.cpp.
enum class Key : std::uint8_t {
    Unknown = 0,
    Escape,
    Space,
    W, A, S, D,
    Left, Right, Up, Down,
    LeftAlt, RightAlt,
    LeftCtrl, RightCtrl,
    LeftShift, RightShift,
    Z,X,C,V,B,N,M,
    F1,F2,F3,F4,F5,F6,F7,F8,F9,F10,F11,F12,
    //JoystickDPADUp, JoystickDPADDown, JoystickDPADLeft, JoystickDPADRight, // placeholder for future gamepad support
    Count // must stay last: it is the number of keys, not a real key
};

// Keyboard state, rebuilt from SDL events every frame.
//
// Frame protocol (called by Application):
//   1. BeginFrame()          - once, BEFORE polling events
//   2. HandleEvent(event)    - for every event from SDL_PollEvent
//   3. IsKeyDown / WasKeyPressed - from Update() and anywhere later in the frame
class Input {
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
        bool down    = false; // level: is the key held right now
        bool pressed = false; // edge: went down during this frame
        bool released = false; // edge: went up during this frame
    };

    static constexpr std::size_t kKeyCount = static_cast<std::size_t>(Key::Count);
    static constexpr std::size_t Index(Key key) { return static_cast<std::size_t>(key); }

    std::array<KeyState, kKeyCount> m_keys{};
};

} // namespace iskra