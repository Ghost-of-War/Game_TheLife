#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include "device/VulkanDevice.h"
#include "geometry/Vertex.h"

class Mesh {
public:
    Mesh(VulkanDevice& device, 
         const std::vector<Vertex>& vertices, 
         const std::vector<uint16_t>& indices,
         const std::vector<InstanceData>& instances);
    ~Mesh();

    void draw(VkCommandBuffer commandBuffer);
    void UpdateInstances(const std::vector<InstanceData>& instances);

private:

    static constexpr uint32_t MAX_INSTANCES = 10000000;
    uint32_t maxInstanceCapacity;

    VulkanDevice& device;

    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;

    VkBuffer indexBuffer;
    VkDeviceMemory indexBufferMemory;

    VkBuffer instanceBuffer;
    VkDeviceMemory instanceBufferMemory;
    
    uint32_t indexCount;
    uint32_t instanceCount;

    void createVertexBuffer(const std::vector<Vertex>& vertices);
    void createIndexBuffer(const std::vector<uint16_t>& indices);
    void createInstanceBuffer(const std::vector<InstanceData>& instances);
};