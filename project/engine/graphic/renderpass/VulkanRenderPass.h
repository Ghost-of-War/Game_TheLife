#pragma once
#include <vulkan/vulkan.h>
#include "device/VulkanDevice.h"
#include "swapchain/VulkanSwapchain.h"

class VulkanRenderPass {
public:
    VulkanRenderPass(VulkanDevice& device, VulkanSwapchain& swapchain);
    ~VulkanRenderPass();
    void Cleanup();

    VkRenderPass getRenderPass() const { return renderPass; }

private:
    VulkanDevice& device;
    VkRenderPass renderPass;
};