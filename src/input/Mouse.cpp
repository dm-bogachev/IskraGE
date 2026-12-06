#include "input/Mouse.hpp"
#include <SDL3/SDL.h>

namespace iskra {

namespace {

// SDL numbers buttons from 1. Returns MouseButton::Count for buttons we do not support.
MouseButton ToMouseButton(std::uint8_t sdlButton)
{
    switch (sdlButton) {
        case SDL_BUTTON_LEFT:   return MouseButton::Left;
        case SDL_BUTTON_MIDDLE: return MouseButton::Middle;
        case SDL_BUTTON_RIGHT:  return MouseButton::Right;
        case SDL_BUTTON_X1:     return MouseButton::X1;
        case SDL_BUTTON_X2:     return MouseButton::X2;
        default:                return MouseButton::Count;
    }
}

} // namespace

void Mouse::BeginFrame()
{
    for (ButtonState& state : m_buttons) {
        state.pressed = false;
        state.released = false;
    }
    m_deltaX = 0.0f;
    m_deltaY = 0.0f;
    m_wheelY = 0.0f;
}

void Mouse::HandleEvent(const SDL_Event& event)
{
    switch (event.type) {
        case SDL_EVENT_MOUSE_MOTION:
            m_x = event.motion.x;
            m_y = event.motion.y;
            m_deltaX += event.motion.xrel; // += : many events may arrive in one frame
            m_deltaY += event.motion.yrel;

            break;

        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            const MouseButton button = ToMouseButton(event.button.button);
            if (button == MouseButton::Count) {
                break;
            }
            ButtonState& state = m_buttons[Index(button)];
            state.down = true;
            state.pressed = true;
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_UP: {
            const MouseButton button = ToMouseButton(event.button.button);
            if (button == MouseButton::Count) {
                break;
            }
            ButtonState& state = m_buttons[Index(button)];
            state.down = false;
            state.released = true;
            break;
        }

        case SDL_EVENT_MOUSE_WHEEL:
            m_wheelY += event.wheel.y;
            break;

        default:
            break;
    }
}

bool Mouse::IsButtonDown(MouseButton b)      const { return m_buttons[Index(b)].down; }
bool Mouse::WasButtonPressed(MouseButton b)  const { return m_buttons[Index(b)].pressed; }
bool Mouse::WasButtonReleased(MouseButton b) const { return m_buttons[Index(b)].released; }

} // namespace iskra
