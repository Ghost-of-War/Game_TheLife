#pragma once
#include <vulkan/vulkan.h>
#include "device/VulkanDevice.h" 

class VulkanCommandPool {
public:
    VulkanCommandPool(VulkanDevice& device);
    ~VulkanCommandPool();

    VkCommandPool getCommandPool() const { return commandPool; }

    VkCommandBuffer createCommandBuffer();

private:
    VulkanDevice& device;
    VkCommandPool commandPool;
};