#include "core/Log.hpp"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <mutex>

namespace iskra::log {

namespace {

#ifdef NDEBUG
constexpr Level kDefaultLevel = Level::Info;
#else
constexpr Level kDefaultLevel = Level::Debug;
#endif

std::atomic<Level> g_minLevel{kDefaultLevel};
std::mutex g_writeMutex; // keeps lines from different threads from interleaving

constexpr const char* LevelName(Level level) {
    switch (level) {
    case Level::Trace:
        return "TRACE";
    case Level::Debug:
        return "DEBUG";
    case Level::Info:
        return "INFO ";
    case Level::Warn:
        return "WARN ";
    case Level::Error:
        return "ERROR";
    case Level::Critical:
        return "CRIT ";
    }
    return "NONE "; // should never happen, but avoids compiler warning
}
const auto g_startTime = std::chrono::steady_clock::now();

} // namespace

void SetMinLevel(Level level) {
    g_minLevel.store(level);
}

void Write(Level level, std::string_view message) {
    if (level < g_minLevel.load()) {
        return;
    }
    std::lock_guard lock(g_writeMutex);
    // Warnings and errors go to stderr, the rest to stdout.
    std::FILE* out = (level >= Level::Warn) ? stderr : stdout;

    double elapsedSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - g_startTime).count();

    std::fprintf(out, "[%8.3f] [%s] %.*s\n", elapsedSeconds, LevelName(level), static_cast<int>(message.size()),
                 message.data());
    std::fflush(out);
}

} // namespace iskra::log