#pragma once
#include <cstdint>

namespace iskra {
// Engine-level key identifiers. Game code, scripts and the editor will use these,
// never SDL scancodes: SDL stays an implementation detail of the input module.
enum class Key : std::uint8_t {
    Unknown = 0,
    Escape,
    Space,
    W,
    A,
    S,
    D,
    Left,
    Right,
    Up,
    Down,
    LeftAlt,
    RightAlt,
    LeftCtrl,
    RightCtrl,
    LeftShift,
    RightShift,
    Z,
    X,
    C,
    V,
    B,
    N,
    M,
    F1,
    F2,
    F3,
    F4,
    F5,
    F6,
    F7,
    F8,
    F9,
    F10,
    F11,
    F12,
    Count // must stay last: it is the number of keys, not a real key
};
} // namespace iskra