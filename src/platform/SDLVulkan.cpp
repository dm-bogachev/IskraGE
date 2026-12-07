#include "platform/SDLVulkan.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <stdexcept>
#include <string>

namespace iskra::platform {

std::vector<const char*> GetVulkanInstanceExtensions() {
    Uint32 extensionCount = 0;
    const char* const* extensions = SDL_Vulkan_GetInstanceExtensions(&extensionCount);
    if (extensions == nullptr) {
        throw std::runtime_error(std::string("SDL_Vulkan_GetInstanceExtensions failed: ") + SDL_GetError());
    }

    return std::vector<const char*>(extensions, extensions + extensionCount);
}

} // namespace iskra::platform
