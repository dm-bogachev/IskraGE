#include "input/Input.hpp"

#include <SDL3/SDL.h>

namespace iskra {

namespace {

// Physical key position (scancode), not the character on the key (keycode):
// W/A/S/D stay in the same place on AZERTY, Dvorak, Cyrillic layouts, etc.
Key ToKey(SDL_Scancode scancode)
{
    switch (scancode) {
        case SDL_SCANCODE_ESCAPE: return Key::Escape;
        case SDL_SCANCODE_SPACE:  return Key::Space;
        case SDL_SCANCODE_W:      return Key::W;
        case SDL_SCANCODE_A:      return Key::A;
        case SDL_SCANCODE_S:      return Key::S;
        case SDL_SCANCODE_D:      return Key::D;
        case SDL_SCANCODE_LEFT:   return Key::Left;
        case SDL_SCANCODE_RIGHT:  return Key::Right;
        case SDL_SCANCODE_UP:     return Key::Up;
        case SDL_SCANCODE_DOWN:   return Key::Down;
        case SDL_SCANCODE_LALT:   return Key::LeftAlt;
        case SDL_SCANCODE_RALT:   return Key::RightAlt;
        case SDL_SCANCODE_LCTRL:  return Key::LeftCtrl;
        case SDL_SCANCODE_RCTRL:  return Key::RightCtrl;
        case SDL_SCANCODE_LSHIFT: return Key::LeftShift;
        case SDL_SCANCODE_RSHIFT: return Key::RightShift;
        case SDL_SCANCODE_Z:      return Key::Z;
        case SDL_SCANCODE_X:      return Key::X;
        case SDL_SCANCODE_C:      return Key::C;
        case SDL_SCANCODE_V:      return Key::V;
        case SDL_SCANCODE_B:      return Key::B;
        case SDL_SCANCODE_N:      return Key::N;
        case SDL_SCANCODE_M:      return Key::M;
        case SDL_SCANCODE_F1:     return Key::F1;
        case SDL_SCANCODE_F2:     return Key::F2;
        case SDL_SCANCODE_F3:     return Key::F3;
        case SDL_SCANCODE_F4:     return Key::F4;
        case SDL_SCANCODE_F5:     return Key::F5;
        case SDL_SCANCODE_F6:     return Key::F6;
        case SDL_SCANCODE_F7:     return Key::F7;
        case SDL_SCANCODE_F8:     return Key::F8;
        case SDL_SCANCODE_F9:     return Key::F9;
        case SDL_SCANCODE_F10:    return Key::F10;
        case SDL_SCANCODE_F11:    return Key::F11;
        case SDL_SCANCODE_F12:    return Key::F12;
        /*
        case SDL_GAMEPAD_BUTTON_DPAD_UP: return Key::JoystickDPADUp; // placeholder for future gamepad support
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return Key::JoystickDPADDown; // placeholder for future gamepad support
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return Key::JoystickDPADLeft; // placeholder for future gamepad support
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return Key::JoystickDPADRight; // placeholder for future gamepad support
        */
        default:                  return Key::Unknown;
    }
}

} // namespace

void Input::BeginFrame()
{
    for (KeyState& state : m_keys) {
        state.pressed = false;
        state.released = false;
    }
}

void Input::HandleEvent(const SDL_Event& event)
{
    switch (event.type) {
/* For future gamepad support: SDL_EVENT_JOYSTICK_BUTTON_DOWN and SDL_EVENT_JOYSTICK_BUTTON_UP are not used yet, but they will be needed when the engine supports gamepads. The code below is a placeholder for that future support.


        case SDL_EVENT_JOYSTICK_BUTTON_DOWN:
            if (event.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_UP) {
                KeyState& state = m_keys[Index(Key::JoystickDPADUp)];
                state.down = true;
                state.pressed = true;
            } else if (event.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_DOWN) {
                KeyState& state = m_keys[Index(Key::JoystickDPADDown)];
                state.down = true;
                state.pressed = true;
            } else if (event.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_LEFT) {
                KeyState& state = m_keys[Index(Key::JoystickDPADLeft)];
                state.down = true;
                state.pressed = true;
            } else if (event.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_RIGHT) {
                KeyState& state = m_keys[Index(Key::JoystickDPADRight)];
                state.down = true;
                state.pressed = true;
            }

        case SDL_EVENT_JOYSTICK_BUTTON_UP:
            if (event.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_UP) {
                KeyState& state = m_keys[Index(Key::JoystickDPADUp)];
                state.down = false;
                state.released = true;
            } else if (event.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_DOWN) {
                KeyState& state = m_keys[Index(Key::JoystickDPADDown)];
                state.down = false;
                state.released = true;
            } else if (event.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_LEFT) {
                KeyState& state = m_keys[Index(Key::JoystickDPADLeft)];
                state.down = false;
                state.released = true;
            } else if (event.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_RIGHT) {
                KeyState& state = m_keys[Index(Key::JoystickDPADRight)];
                state.down = false;
                state.released = true;
            }
*/
        case SDL_EVENT_KEY_DOWN: {
            // While a key is held the OS sends repeated KEY_DOWN events (typing auto-repeat).
            // They are not new presses, so they must not set "pressed" again.
            if (event.key.repeat) {
                break;
            }
            const Key key = ToKey(event.key.scancode);
            if (key == Key::Unknown) {
                break;
            }
            KeyState& state = m_keys[Index(key)];
            state.down = true;
            state.pressed = true;
            break;
        }

        case SDL_EVENT_KEY_UP: {
            const Key key = ToKey(event.key.scancode);
            if (key == Key::Unknown) {
                break;
            }
            KeyState& state = m_keys[Index(key)];
            state.down = false;
            state.released = true;
            break;
        }

        default:
            break;
    }
}

bool Input::IsKeyDown(Key key)      const { return m_keys[Index(key)].down; }
bool Input::WasKeyPressed(Key key)  const { return m_keys[Index(key)].pressed; }
bool Input::WasKeyReleased(Key key) const { return m_keys[Index(key)].released; }

} // namespace iskra