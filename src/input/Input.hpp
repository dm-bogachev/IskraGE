#pragma once

#include "input/Keyboard.hpp"
#include "input/Mouse.hpp"

union SDL_Event;

namespace iskra {

// Aggregates input devices and hands them the frame protocol.
// Application talks only to Input; devices know nothing about each other.
class Input {
public:
    void BeginFrame() {
        m_keyboard.BeginFrame();
        m_mouse.BeginFrame();
    }
    void HandleEvent(const SDL_Event& event) {
        m_keyboard.HandleEvent(event);
        m_mouse.HandleEvent(event);
    }

    const Keyboard& GetKeyboard() const { return m_keyboard; }
    const Mouse& GetMouse() const { return m_mouse; }

private:
    Keyboard m_keyboard;
    Mouse m_mouse;
};

} // namespace iskra