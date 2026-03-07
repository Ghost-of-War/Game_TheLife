#pragma once
#include <memory>
#include <iostream>

#include "engine/core/Window.h"
#include "engine/graphic/device/VulkanDevice.h"
#include "engine/graphic/swapchain/VulkanSwapchain.h"
#include "engine/graphic/pipeline/VulkanPipeline.h"
#include "engine/graphic/renderpass/VulkanRenderPass.h"
#include "engine/graphic/renderer/VulkanRenderer.h"
#include "engine/graphic/geometry/mesh/Mesh.h"
#include "engine/scene/Camera.h"

struct WindowSettings {
    std::string title;
    int width;
    int height;
};

class Engine {
public:
    Engine(const WindowSettings& settings);
    ~Engine();

    void Run();

    bool Update();
    void Render(std::vector<Mesh*>& meshes);
    void WaitIdle() { vkDeviceWaitIdle(device.getLogicalDevice()); }

    VulkanDevice& GetDevice() { return device; }
    Window& GetWindow() { return window; }
    VulkanRenderer& GetRenderer() { return *renderer; }
    VulkanPipeline& GetPipeline() { return *pipeline; }
    Camera& GetCamera() {return camera; }

private:
    Window window;
    VulkanDevice device;
    Camera camera;

    VulkanSwapchain* swapchain;
    VulkanRenderPass* renderPass;
    VulkanPipeline* pipeline;
    VulkanRenderer* renderer;
    Mesh* mesh;

    void InitVulkan();
    void Cleanup();
};