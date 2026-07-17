#pragma once
#include "engine/core/Window.h"
#include <vulkan/vulkan.h>
#include <string>
#include <vector>
#include <optional>

struct QueueFamilyIndices {
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;

    bool isComplete() {
        return graphicsFamily.has_value() && presentFamily.has_value();
    }
};

class VulkanDevice{
private:
    Window& m_window;

    VkInstance m_instance = VK_NULL_HANDLE;
    VkSurfaceKHR m_surface = VK_NULL_HANDLE;
    VkPhysicalDevice m_physicalDevice = VK_NULL_HANDLE;
    VkDevice m_device = VK_NULL_HANDLE; 

    VkQueue m_graphicsQueue  = VK_NULL_HANDLE;

    std::string m_deviceName = "Unknown GPU";
    
//#ifdef NDEBUG
    const bool enableValidationLayers = false;
// #else
//    const bool enableValidationLayers = true;
//#endif

    const std::vector<const char*> validationLayers = { "VK_LAYER_KHRONOS_validation" };
    const std::vector<const char*> deviceExtensions = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

    void createInstance();
    void createSurface();
    void pickPhysicalDevice();
    void createLogicalDevice();

    bool checkValidationLayerSupport();
    bool isDeviceSuitable(VkPhysicalDevice device);

    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);

public:
    VulkanDevice(Window& window);
    ~VulkanDevice();

    VulkanDevice(const VulkanDevice&) = delete;
    VulkanDevice& operator=(const VulkanDevice&) = delete;

    VkDevice getDevice() { return m_device; }
    VkInstance getInstance() { return m_instance; }
    VkSurfaceKHR getSurface() { return m_surface; }
    VkPhysicalDevice getPhysicalDevice() { return m_physicalDevice; }
    VkQueue getGraphicsQueue() { return m_graphicsQueue; }
    VkQueue getPresentQueue() { return m_graphicsQueue; }
    VkDevice getLogicalDevice() { return m_device; }
    QueueFamilyIndices findPhysicalQueueFamilies() { return findQueueFamilies(m_physicalDevice);}

    std::string getDeviceName() { return m_deviceName; }

    void createBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory);

    uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);
};