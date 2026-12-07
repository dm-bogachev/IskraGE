#include "renderer/VulkanInstance.hpp"

#include "core/Log.hpp"

#include <volk.h>

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>

namespace iskra::renderer {

VulkanInstance::VulkanInstance(ProcAddress getInstanceProcAddr, std::span<const char* const> extensions) {
    const auto typedGetInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(getInstanceProcAddr);
    if (typedGetInstanceProcAddr == nullptr) {
        throw std::runtime_error("VulkanInstance: vkGetInstanceProcAddr is null");
    }

    volkInitializeCustom(typedGetInstanceProcAddr);

    std::uint32_t instanceVersion = VK_API_VERSION_1_0;
    if (vkEnumerateInstanceVersion != nullptr) {
        const VkResult result = vkEnumerateInstanceVersion(&instanceVersion);
        if (result != VK_SUCCESS) {
            throw std::runtime_error("vkEnumerateInstanceVersion failed with VkResult " +
                                     std::to_string(static_cast<int>(result)));
        }
    } else {
        log::Warn("vkEnumerateInstanceVersion is unavailable; assuming Vulkan 1.0");
    }

    log::Info("Vulkan loader supports API version: {}.{}.{}", VK_API_VERSION_MAJOR(instanceVersion),
              VK_API_VERSION_MINOR(instanceVersion), VK_API_VERSION_PATCH(instanceVersion));

    if (extensions.size() > std::numeric_limits<std::uint32_t>::max()) {
        throw std::length_error("vkCreateInstance received too many extensions");
    }

    VkApplicationInfo applicationInfo{};
    applicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    applicationInfo.pApplicationName = "IskraGE";
    applicationInfo.applicationVersion = VK_MAKE_API_VERSION(0, 0, 0, 1);
    applicationInfo.pEngineName = "IskraGE";
    applicationInfo.engineVersion = VK_MAKE_API_VERSION(0, 0, 0, 1);
    applicationInfo.apiVersion = VK_API_VERSION_1_3;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &applicationInfo;
    createInfo.enabledExtensionCount = static_cast<std::uint32_t>(extensions.size());
    createInfo.ppEnabledExtensionNames = extensions.data();

    VkInstance instance = VK_NULL_HANDLE;
    const VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);
    if (result != VK_SUCCESS) {
        throw std::runtime_error("vkCreateInstance failed with VkResult " +
                                 std::to_string(static_cast<int>(result)));
    }

    try {
        volkLoadInstance(instance);

        log::Info("Vulkan instance API version: {}.{}.{}", VK_API_VERSION_MAJOR(applicationInfo.apiVersion),
                  VK_API_VERSION_MINOR(applicationInfo.apiVersion), VK_API_VERSION_PATCH(applicationInfo.apiVersion));
        for (const char* extension : extensions) {
            log::Info("Enabled Vulkan instance extension: {}", extension);
        }

        m_instance = instance;
        log::Info("Vulkan instance created");
    } catch (...) {
        // A destructor is not called when its constructor throws, so release the instance here.
        m_instance = VK_NULL_HANDLE;
        vkDestroyInstance(instance, nullptr);
        throw;
    }
}

VulkanInstance::~VulkanInstance() {
    if (m_instance != nullptr) {
        vkDestroyInstance(m_instance, nullptr);
        log::Info("Vulkan instance destroyed");
    }
}

} // namespace iskra::renderer