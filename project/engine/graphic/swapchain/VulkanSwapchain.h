#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include "device/VulkanDevice.h"

struct SwapChainSupportDetails {
    VkSurfaceCapabilitiesKHR capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;
};

class VulkanSwapchain {
private:    
    VkSwapchainKHR swapChain = VK_NULL_HANDLE;
    VkDevice logicalDevice = VK_NULL_HANDLE;
    
    std::vector<VkImage> swapChainImage;
    std::vector<VkImageView> swapChainImageViews;

    std::vector<VkImage> depthImages;
    std::vector<VkDeviceMemory> depthImageMemorys;
    std::vector<VkImageView> depthImageViews;

    VkFormat swapChainImageFormat;
    VkExtent2D swapChainExtent;

    SwapChainSupportDetails QuerySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR surface);
    VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
    VkPresentModeKHR ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
    VkExtent2D ChooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, Window& window);

    void CreateImageView(VkDevice device);
    void createDepthResources(VkPhysicalDevice physicalDevice);

    std::vector<VkFramebuffer> swapChainFramebuffers;

public:
    void Init(VkInstance instance, VkDevice device, VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, Window &window);
    void Cleanup(VkDevice device);

    VkSwapchainKHR getSwapChain() const { return swapChain; }
    VkFormat getImageFormat() const { return swapChainImageFormat; }
    VkExtent2D getExtent() const { return swapChainExtent; }
    
    
    std::vector<VkImageView> GetImageViews() { return swapChainImageViews; }

    void Recreate(VkInstance instance, VkDevice device, VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, Window& window);

    void createFramebuffers(VkRenderPass renderPass);
    VkFramebuffer getFramebuffer(uint32_t index) const { return swapChainFramebuffers[index]; }
};

