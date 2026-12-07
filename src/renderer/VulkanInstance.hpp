#pragma once

#include <span>

struct VkInstance_T; // opaque Vulkan handle: Vulkan headers do not leak into users of this header

namespace iskra::renderer {

class VulkanInstance {
public:
    // Untyped function pointer: the same trick as in platform::VulkanLibrary.
    using ProcAddress = void (*)();

    // Throws std::runtime_error if instance creation fails.
    // The extensions span is consumed during construction and is not retained; callers may pass a temporary vector.
    VulkanInstance(ProcAddress getInstanceProcAddr, std::span<const char* const> extensions);
    ~VulkanInstance();
    VulkanInstance(const VulkanInstance&) = delete;
    VulkanInstance& operator=(const VulkanInstance&) = delete;

    VkInstance_T* Handle() const { return m_instance; }

private:
    VkInstance_T* m_instance = nullptr;
};

} // namespace iskra::renderer