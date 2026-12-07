#include "app/Application.hpp"

#include "core/Log.hpp"

// #ifndef VK_NO_PROTOTYPES
// #define VK_NO_PROTOTYPES
// #endif

#include <SDL3/SDL.h>
#include <volk.h>
#include <vulkan/vulkan.h>

#include <chrono>
#include <stdexcept>
#include <string>

namespace iskra {

Application::SdlGuard::SdlGuard() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        // If a constructor throws, the destructor of this object is NOT called.
        // That is correct here: nothing was initialized, so nothing to shut down.
        throw std::runtime_error(std::string("SDL_Init failed: ") + SDL_GetError());
    }
    log::Info("SDL initialized, version {}.{}.{}", SDL_MAJOR_VERSION, SDL_MINOR_VERSION, SDL_MICRO_VERSION);
}

Application::SdlGuard::~SdlGuard() {
    SDL_Quit();
    log::Info("SDL shut down");
}

void Application::WindowDeleter::operator()(SDL_Window* window) const noexcept {
    log::Info("Window destroyed");
    SDL_DestroyWindow(window);
}

// Not named CreateWindow on purpose: that is a macro in the Windows API headers.
Application::WindowPtr Application::MakeWindow() {
    log::Info("Creating window");
    // Use API Vulkan for the renderer
    WindowPtr window(SDL_CreateWindow("IskraGE", 1280, 720, SDL_WINDOW_VULKAN));
    if (!window) {
        throw std::runtime_error(std::string("SDL_CreateWindow failed: ") + SDL_GetError());
    }
    return window;
}

// If MakeWindow() throws, the already constructed m_sdl is destroyed automatically
// (SDL_Quit is called). This is the main benefit of RAII.
Application::Application() : m_sdl(), m_window(MakeWindow()) {
    // TODO(tech debt): Move Vulkan initialization and version logging to VulkanInstance.
    const auto getInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(m_vulkanLibrary.GetInstanceProcAddr());
    // if (getInstanceProcAddr == nullptr) {
    //     throw std::runtime_error("vkGetInstanceProcAddr is not available");
    // }

    volkInitializeCustom(getInstanceProcAddr);

    uint32_t instanceVersion = VK_API_VERSION_1_0;
    if (vkEnumerateInstanceVersion != nullptr) {
        const VkResult result = vkEnumerateInstanceVersion(&instanceVersion);
        if (result != VK_SUCCESS) {
            throw std::runtime_error("vkEnumerateInstanceVersion failed with VkResult " +
                                     std::to_string(static_cast<int>(result)));
        }
    } else {
        log::Warn("vkEnumerateInstanceVersion is unavailable; assuming Vulkan 1.0");
    }

    log::Info("Vulkan instance version: {}.{}.{}", VK_API_VERSION_MAJOR(instanceVersion),
              VK_API_VERSION_MINOR(instanceVersion), VK_API_VERSION_PATCH(instanceVersion));
}

void Application::Run() {
    using Clock = std::chrono::steady_clock;

    log::Info("Entering main loop");
    auto previous = Clock::now();

    log::Info("Vulkan header version: {}", VK_HEADER_VERSION);

    while (m_running) {
        const auto now = Clock::now();
        const double dt = std::chrono::duration<double>(now - previous).count();
        previous = now;

        ProcessEvents();
        Update(dt);
        Render();

        // TODO(tech debt): temporary throttle so the empty loop does not use 100% of a core.
        // Remove when the Vulkan renderer with vsync (FIFO present mode) appears.
        SDL_Delay(1);
    }

    log::Info("Main loop finished");
}

void Application::ProcessEvents() {
    m_input.BeginFrame(); // once per frame, BEFORE polling

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        m_input.HandleEvent(event);

        switch (event.type) {
        case SDL_EVENT_QUIT:
            m_running = false;
            break;

        case SDL_EVENT_WINDOW_RESIZED: {
            const int newWidth = event.window.data1;
            const int newHeight = event.window.data2;
            log::Info("Window resized to {}x{}", newWidth, newHeight);
            break;
        }

        case SDL_EVENT_WINDOW_MOVED: {
            const int newX = event.window.data1;
            const int newY = event.window.data2;
            log::Info("Window moved to ({}, {})", newX, newY);
            break;
        }

        default:
            break;
        }
    }
}

void Application::Update(double /*dt*/) {
    // The Escape check moved here: the game logic asks about STATE,
    // it does not care at which moment the SDL event arrived.
    if (m_input.GetKeyboard().WasKeyPressed(Key::Escape)) {
        log::Info("Escape pressed, exiting");
        m_running = false;
    }
    /*
    for (std::size_t i = 0; i < static_cast<std::size_t>(Key::Count); ++i)
    {
        const Key key = static_cast<Key>(i);
        if (m_input.GetKeyboard().WasKeyPressed(key))
        {
            log::Info("Key {} pressed", static_cast<int>(key));
        }
        if (m_input.GetKeyboard().WasKeyReleased(key))
        {
            log::Info("Key {} released", static_cast<int>(key));
        }
        if (m_input.GetKeyboard().IsKeyDown(key))
        {
            log::Info("Key {} is held down", static_cast<int>(key));
        }
    }
    */
    if (m_input.GetKeyboard().WasKeyPressed(Key::F1)) {
        if (SDL_SetWindowRelativeMouseMode(m_window.get(), !SDL_GetWindowRelativeMouseMode(m_window.get()))) {
            log::Warn("Failed to set window relative mouse mode");
        }
    }

    const auto& mouse = m_input.GetMouse();

    if (mouse.DeltaX() != 0.0f || mouse.DeltaY() != 0.0f) {
        log::Info("Mouse moved to ({}, {}), delta ({}, {})", mouse.X(), mouse.Y(), mouse.DeltaX(), mouse.DeltaY());
    }

    if (mouse.WheelY() != 0.0f) {
        log::Info("Mouse wheel Y: {}", mouse.WheelY());
    }

    if (mouse.WasButtonPressed(MouseButton::Left)) {
        auto x = mouse.X();
        auto y = mouse.Y();
        auto deltaX = mouse.DeltaX();
        auto deltaY = mouse.DeltaY();
        log::Info("Mouse left button pressed at ({}, {}, {}, {})", x, y, deltaX, deltaY);
    }
}

void Application::Render() {
    // Empty for now: the Vulkan renderer will be called from here.
}

} // namespace iskra