#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

union SDL_Event; // forward declaration: SDL headers do not leak into users of Mouse

namespace iskra {

enum class MouseButton : std::uint8_t {
    Left,
    Middle,
    Right,
    X1, // "back" side button
    X2, // "forward" side button
    Count // must stay last: it is the number of buttons, not a real button
};

// Mouse state, rebuilt from SDL events every frame. Same frame protocol as Keyboard:
// BeginFrame() before polling, HandleEvent() for every event, then read the state.
//
// Unlike keys, the mouse also has ACCUMULATED values: several motion events can
// arrive in one frame, so movement and wheel are summed up and reset every frame.
class Mouse {
public:
    void BeginFrame();
    void HandleEvent(const SDL_Event& event);

    bool IsButtonDown(MouseButton button) const;
    bool WasButtonPressed(MouseButton button) const;
    bool WasButtonReleased(MouseButton button) const;

    // Last known cursor position in WINDOW coordinates (not pixels), origin at top-left.
    float X() const { return m_x; }
    float Y() const { return m_y; }

    // Movement during this frame (sum of all motion events), in window coordinates.
    float DeltaX() const { return m_deltaX; }
    float DeltaY() const { return m_deltaY; }

    // Wheel scrolled during this frame (sum). Sign depends on the OS "natural scrolling" setting.
    float WheelY() const { return m_wheelY; }

private:
    struct ButtonState {
        bool down     = false;
        bool pressed  = false;
        bool released = false;
    };

    static constexpr std::size_t kButtonCount = static_cast<std::size_t>(MouseButton::Count);
    static constexpr std::size_t Index(MouseButton button) { return static_cast<std::size_t>(button); }

    std::array<ButtonState, kButtonCount> m_buttons{};
    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_deltaX = 0.0f;
    float m_deltaY = 0.0f;
    float m_wheelY = 0.0f;
};

} // namespace iskra