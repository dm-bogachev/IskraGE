#pragma once

#include "input/Input.hpp"
#include "platform/VulkanLibrary.hpp"
#include "renderer/VulkanInstance.hpp"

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

    // Order is SDL -> Vulkan loader -> window -> instance -> future surface.
    // Reverse destruction then releases a surface before its window and instance dependencies.
    SdlGuard m_sdl;
    platform::VulkanLibrary m_vulkanLibrary;
    WindowPtr m_window;
    renderer::VulkanInstance m_vulkanInstance;

    Input m_input;
    bool m_running = true;
};

} // namespace iskra