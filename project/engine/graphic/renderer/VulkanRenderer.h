#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include "device/VulkanDevice.h"
#include "swapchain/VulkanSwapchain.h"
#include "pipeline/VulkanPipeline.h"
#include "renderpass/VulkanRenderPass.h"
#include "commands/VulkanCommandPool.h"
#include "geometry/UniformBufferObject.h"
#include "geometry/mesh/Mesh.h"
#include "sync/VulkanSync.h"

class VulkanRenderer {
public:
    VulkanRenderer(VulkanDevice& device, VulkanSwapchain& swapchain, VulkanRenderPass& renderpass, VulkanPipeline& pipeline);
    ~VulkanRenderer();

    void Draw(VulkanPipeline& pipeline, std::vector<Mesh*>& meshes, const glm::mat4& viewMatrix, const glm::mat4& projMatrix);

    void Resize();

private:
    VulkanDevice& device;
    VulkanSwapchain& swapchain;
    VulkanRenderPass& renderPass;
    VulkanPipeline& pipeline;


    VulkanCommandPool* commandPool;
    VulkanSync* syncObjects; 

    std::vector<VkCommandBuffer> commandBuffers;
    std::vector<VkFence> imagesInFlight;
    std::vector<VkSemaphore> renderFinishedSemaphores;

    std::vector<VkBuffer> uniformBuffers;
    std::vector<VkDeviceMemory> uniformBuffersMemory;
    std::vector<void*> uniformBuffersMapped;

    VkDescriptorPool descriptorPool;
    std::vector<VkDescriptorSet> descriptorSets;

    const int MAX_FRAMES_IN_FLIGHT = 3;
    uint32_t currentFrame = 0;
    bool isResized = false;

    void createCommandBuffers();
    void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex, VulkanPipeline& pipeline, std::vector<Mesh*>& meshes);

    void createUniformBuffers();
    void updateUniformBuffer(uint32_t currentImage, const glm::mat4& viewMatrix, const glm::mat4& projMatrix);

    void createDescriptorPool();
    void createDescriptorSets();
};




   