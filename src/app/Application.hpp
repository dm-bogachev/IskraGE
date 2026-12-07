#pragma once

#include "input/Input.hpp"
#include "volk.h"
#include "platform/VulkanLibrary.hpp"

#include <memory>

struct SDL_Window; // forward declaration: SDL headers do not leak into users of this header

namespace iskra {

// Owns the whole lifetime of the program: SDL, the main window and the main loop.
// Construction may throw std::runtime_error if a fatal initialization error occurs.
class Application {
public:
    Application();

    // RAII: all cleanup is done by the members, so no explicit destructor is needed
    // ("rule of zero"). Copying is forbidden: two copies would own one window.
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void Run();

private:
    // Initializes SDL in the constructor, shuts it down in the destructor.
    struct SdlGuard {
        SdlGuard();
        ~SdlGuard();
        SdlGuard(const SdlGuard&) = delete;
        SdlGuard& operator=(const SdlGuard&) = delete;
    };

    struct WindowDeleter {
        void operator()(SDL_Window* window) const noexcept;
    };
    using WindowPtr = std::unique_ptr<SDL_Window, WindowDeleter>;

    static WindowPtr MakeWindow();

    void ProcessEvents();
    void Update(double dt);
    void Render();

    // ORDER MATTERS: members are constructed in declaration order and destroyed in reverse.
    // VulkanLibrary requires initialized SDL, and the Vulkan window requires the loaded library.
    
    SdlGuard m_sdl;
    platform::VulkanLibrary m_vulkanLibrary;
    WindowPtr m_window;
    
    Input m_input;
    bool m_running = true;
};

} // namespace iskra