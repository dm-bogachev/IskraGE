#pragma once

namespace iskra::platform {

// RAII guard for the system Vulkan loader (vulkan-1.dll / libvulkan.so.1), loaded through SDL.
// SDL video must already be initialized (declare it after SdlGuard).
// Throws std::runtime_error if the loader is not installed.
class VulkanLibrary {
public:
    using FunctionPointer = void (*)();

    VulkanLibrary();
    ~VulkanLibrary();
    VulkanLibrary(const VulkanLibrary&) = delete;
    VulkanLibrary& operator=(const VulkanLibrary&) = delete;

    // vkGetInstanceProcAddr as an untyped pointer: platform/ must not know Vulkan types.
    // The renderer casts it to PFN_vkGetInstanceProcAddr.
    FunctionPointer GetInstanceProcAddr() const { return m_getInstanceProcAddr; }

private:
    FunctionPointer m_getInstanceProcAddr = nullptr;
};

} // namespace iskra::platform