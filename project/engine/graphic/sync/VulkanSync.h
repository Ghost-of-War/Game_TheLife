#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include "device/VulkanDevice.h"

class VulkanSync {
public:
    VulkanSync(VulkanDevice& device, int maxFramesInFlight);
    ~VulkanSync();

    VkSemaphore getImageAvailableSemaphore(int currentFrame) const { return imageAvailableSemaphores[currentFrame]; }
    VkSemaphore getRenderFinishedSemaphore(int currentFrame) const { return renderFinishedSemaphores[currentFrame]; }
    VkFence getInFlightFence(int currentFrame) const { return inFlightFences[currentFrame]; }

    void waitForFence(int currentFrame);
    void resetFence(int currentFrame);

private:
    VulkanDevice& device;
    int maxFramesInFlight;

    std::vector<VkSemaphore> imageAvailableSemaphores;
    std::vector<VkSemaphore> renderFinishedSemaphores;
    std::vector<VkFence> inFlightFences;
};