#include "Mesh.h"
#include <cstring>
#include <iostream>

Mesh::Mesh(VulkanDevice& device, 
    const std::vector<Vertex>& vertices, 
    const std::vector<uint16_t>& indices,
    const std::vector<InstanceData>& instances): device(device) {
    
    indexCount = static_cast<uint32_t>(indices.size());
    instanceCount = static_cast<uint32_t>(instances.size());

    createVertexBuffer(vertices);
    createIndexBuffer(indices);
    createInstanceBuffer(instances);
    std::cout << "[DEBUG] Mesh created! Indices: " << indexCount << ", Instances: " << instanceCount << std::endl;
}

Mesh::~Mesh() {
    vkDestroyBuffer(device.getLogicalDevice(), instanceBuffer, nullptr);
    vkFreeMemory(device.getLogicalDevice(), instanceBufferMemory, nullptr);

    vkDestroyBuffer(device.getLogicalDevice(), indexBuffer, nullptr);
    vkFreeMemory(device.getLogicalDevice(), indexBufferMemory, nullptr);

    vkDestroyBuffer(device.getLogicalDevice(), vertexBuffer, nullptr);
    vkFreeMemory(device.getLogicalDevice(), vertexBufferMemory, nullptr);
}

void Mesh::createVertexBuffer(const std::vector<Vertex>& vertices) {
    VkDeviceSize bufferSize = sizeof(vertices[0]) * vertices.size();

    device.createBuffer(
        bufferSize,
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        vertexBuffer,
        vertexBufferMemory
    );

    void* data;
    vkMapMemory(device.getLogicalDevice(), vertexBufferMemory, 0, bufferSize, 0, &data);
    memcpy(data, vertices.data(), (size_t)bufferSize);
    vkUnmapMemory(device.getLogicalDevice(), vertexBufferMemory);
}

void Mesh::createIndexBuffer(const std::vector<uint16_t>& indices) {
    VkDeviceSize bufferSize = sizeof(indices[0]) * indices.size();

    device.createBuffer(
        bufferSize,
        VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        indexBuffer,
        indexBufferMemory
    );

    void* data;
    vkMapMemory(device.getLogicalDevice(), indexBufferMemory, 0, bufferSize, 0, &data);
    memcpy(data, indices.data(), (size_t)bufferSize);
    vkUnmapMemory(device.getLogicalDevice(), indexBufferMemory);
}

void Mesh::createInstanceBuffer(const std::vector<InstanceData>& instances) {
    VkDeviceSize bufferSize = sizeof(instances[0]) * instances.size();

    device.createBuffer(
        bufferSize,
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        instanceBuffer,
        instanceBufferMemory
    );

    void* data;
    vkMapMemory(device.getLogicalDevice(), instanceBufferMemory, 0, bufferSize, 0, &data);
    memcpy(data, instances.data(), (size_t)bufferSize);
    vkUnmapMemory(device.getLogicalDevice(), instanceBufferMemory);
}

void Mesh::draw(VkCommandBuffer commandBuffer) {
    VkBuffer buffers[] = {vertexBuffer, instanceBuffer};
    VkDeviceSize offsets[] = {0, 0};
    
    vkCmdBindVertexBuffers(commandBuffer, 0, 2, buffers, offsets);

    vkCmdBindIndexBuffer(commandBuffer, indexBuffer, 0, VK_INDEX_TYPE_UINT16);

    vkCmdDrawIndexed(commandBuffer, indexCount, instanceCount, 0, 0, 0);
}

void Mesh::UpdateInstances(const std::vector<InstanceData>& instances) {
    VkDeviceSize bufferSize = sizeof(instances[0]) * instances.size();

    void* data;
    vkMapMemory(device.getLogicalDevice(), instanceBufferMemory, 0, bufferSize, 0, &data);
    
    memcpy(data, instances.data(), (size_t)bufferSize);
    
    // Закрываем память
    vkUnmapMemory(device.getLogicalDevice(), instanceBufferMemory);
}