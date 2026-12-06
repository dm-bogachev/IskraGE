#pragma once

#include <format>
#include <string_view>
#include <utility>

namespace iskra::log {

enum class Level { Trace, Debug, Info, Warn, Error, Critical };

// Messages below this level are dropped.
// Default: Debug in debug builds, Info otherwise.
void SetMinLevel(Level level);

// Low-level entry point: writes an already formatted message.
void Write(Level level, std::string_view message);

// Formats the message (std::format syntax) and writes it.
// std::format_string checks the format string against the arguments
// at COMPILE time, so a wrong "{}" count is a build error, not a runtime bug.
template <typename... Args> void Log(Level level, std::format_string<Args...> fmt, Args&&... args) {
    Write(level, std::format(fmt, std::forward<Args>(args)...));
}

template <typename... Args> void Trace(std::format_string<Args...> f, Args&&... a) {
    Log(Level::Trace, f, std::forward<Args>(a)...);
}
template <typename... Args> void Debug(std::format_string<Args...> f, Args&&... a) {
    Log(Level::Debug, f, std::forward<Args>(a)...);
}
template <typename... Args> void Info(std::format_string<Args...> f, Args&&... a) {
    Log(Level::Info, f, std::forward<Args>(a)...);
}
template <typename... Args> void Warn(std::format_string<Args...> f, Args&&... a) {
    Log(Level::Warn, f, std::forward<Args>(a)...);
}
template <typename... Args> void Error(std::format_string<Args...> f, Args&&... a) {
    Log(Level::Error, f, std::forward<Args>(a)...);
}
template <typename... Args> void Critical(std::format_string<Args...> f, Args&&... a) {
    Log(Level::Critical, f, std::forward<Args>(a)...);
}

} // namespace iskra::log