#include "platform/VulkanLibrary.hpp"

#include "core/Log.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <stdexcept>
#include <string>

namespace iskra::platform {

VulkanLibrary::VulkanLibrary() {
    // nullptr: load the default Vulkan loader of this platform.
    if (!SDL_Vulkan_LoadLibrary(nullptr)) {
        throw std::runtime_error(std::string("Vulkan loader not found: ") + SDL_GetError());
    }

    m_getInstanceProcAddr = SDL_Vulkan_GetVkGetInstanceProcAddr();
    if (m_getInstanceProcAddr == nullptr) {
        // If a constructor throws, the destructor is NOT called, so we undo the load by hand.
        const std::string error = SDL_GetError();
        SDL_Vulkan_UnloadLibrary();
        throw std::runtime_error("vkGetInstanceProcAddr is not available: " + error);
    }
    log::Info("Vulkan library loaded");
}

VulkanLibrary::~VulkanLibrary() {
    SDL_Vulkan_UnloadLibrary();
    log::Info("Vulkan library unloaded");
}

} // namespace iskra::platform