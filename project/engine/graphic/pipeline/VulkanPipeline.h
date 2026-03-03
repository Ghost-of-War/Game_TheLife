#pragma once
#include <string>
#include <vector>
#include <vulkan/vulkan.h>
#include "device/VulkanDevice.h"
#include "renderpass/VulkanRenderPass.h"

class VulkanPipeline {
public:
    VulkanPipeline(VulkanDevice& device, VulkanRenderPass& renderPass, const std::string& vertPath, const std::string& fragPath);
    ~VulkanPipeline();

    VkPipeline getPipeline() const { return graphicsPipeline; }
    VkPipelineLayout getPipelineLayout() const { return pipelineLayout; }
    VkDescriptorSetLayout getDescriptorSetLayout() const { return descriptorSetLayout; }

private:
    VulkanDevice& device;
    
    VkPipeline graphicsPipeline;
    VkPipelineLayout pipelineLayout;
    VkDescriptorSetLayout descriptorSetLayout;

    static std::vector<char> readFile(const std::string& filename);
    VkShaderModule createShaderModule(const std::vector<char>& code);

    void createGraphicsPipeline(const std::string& vertPath, const std::string& fragPath, VulkanRenderPass& renderPass);
};