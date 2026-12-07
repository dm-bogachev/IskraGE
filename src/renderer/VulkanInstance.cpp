#include "renderer/VulkanInstance.hpp"

#include "core/Log.hpp"

#include <volk.h>

#include <cstdint>
#include <stdexcept>
#include <string>

namespace iskra::renderer {

namespace {

const char* VkResultName(VkResult result) {
    switch (result) {
    case VK_ERROR_INCOMPATIBLE_DRIVER:
        return "VK_ERROR_INCOMPATIBLE_DRIVER";
    case VK_ERROR_EXTENSION_NOT_PRESENT:
        return "VK_ERROR_EXTENSION_NOT_PRESENT";
    case VK_ERROR_LAYER_NOT_PRESENT:
        return "VK_ERROR_LAYER_NOT_PRESENT";
    case VK_ERROR_INITIALIZATION_FAILED:
        return "VK_ERROR_INITIALIZATION_FAILED";
    case VK_ERROR_OUT_OF_HOST_MEMORY:
        return "VK_ERROR_OUT_OF_HOST_MEMORY";
    default:
        return nullptr;
    }
}

void Check(VkResult result, const char* what) {
    if (result == VK_SUCCESS) {
        return;
    }

    const char* resultName = VkResultName(result);
    const std::string description = resultName != nullptr
                                        ? resultName
                                        : "VkResult " + std::to_string(static_cast<int>(result));
    throw std::runtime_error(std::string(what) + " failed with " + description);
}

} // namespace

VulkanInstance::VulkanInstance(ProcAddress getInstanceProcAddr, std::span<const char* const> extensions) {
    const auto typedGetInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(getInstanceProcAddr);
    if (typedGetInstanceProcAddr == nullptr) {
        throw std::runtime_error("VulkanInstance: vkGetInstanceProcAddr is null");
    }

    volkInitializeCustom(typedGetInstanceProcAddr);

    std::uint32_t instanceVersion = VK_API_VERSION_1_0;
    if (vkEnumerateInstanceVersion == nullptr) {
        throw std::runtime_error("Vulkan loader is too old, Vulkan 1.3 is required");
    }
    Check(vkEnumerateInstanceVersion(&instanceVersion), "vkEnumerateInstanceVersion");

    log::Info("Vulkan loader supports API version: {}.{}.{}", VK_API_VERSION_MAJOR(instanceVersion),
              VK_API_VERSION_MINOR(instanceVersion), VK_API_VERSION_PATCH(instanceVersion));

    if (instanceVersion < VK_API_VERSION_1_3) {
        throw std::runtime_error("Vulkan loader is too old, Vulkan 1.3 is required");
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
    Check(vkCreateInstance(&createInfo, nullptr, &instance), "vkCreateInstance");

    try {
        // Keep this first: it loads vkDestroyInstance, which the catch block needs for cleanup.
        volkLoadInstance(instance);

        log::Info("Requested Vulkan API version: {}.{}.{}", VK_API_VERSION_MAJOR(applicationInfo.apiVersion),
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