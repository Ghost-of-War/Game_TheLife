#include "Engine.h"

Engine::Engine(const WindowSettings& settings) : window(settings.title, settings.width, settings.height), device(window)
 {
    InitVulkan();
}

Engine::~Engine() {
    Cleanup();
}

void Engine::InitVulkan() {
    swapchain = new VulkanSwapchain();
    swapchain->Init(device.getInstance(), device.getLogicalDevice(), device.getPhysicalDevice(), device.getSurface(), window);

    renderPass = new VulkanRenderPass(device, *swapchain);

    swapchain->createFramebuffers(renderPass->getRenderPass());

    pipeline = new VulkanPipeline(device, *renderPass, "shaders/shader.vert.spv", "shaders/shader.frag.spv");

    renderer = new VulkanRenderer(device, *swapchain, *renderPass, *pipeline);
    
    std::cout << "--- Application Initialized ---" << std::endl;
}

void Engine::Cleanup() {
    
    delete renderer;
    delete pipeline;
    
    renderPass->Cleanup();
    delete renderPass;
    
    swapchain->Cleanup(device.getLogicalDevice());
    delete swapchain;
    
    std::cout << "--- Application Closed ---" << std::endl;
}

bool Engine::Update() {
    window.pollEvents();


    if (window.wasResized()) {
        window.resetResizeFlag();
        vkDeviceWaitIdle(device.getLogicalDevice());
        swapchain->Recreate(
            device.getInstance(), 
            device.getLogicalDevice(), 
            device.getPhysicalDevice(), 
            device.getSurface(), 
            window
        );
        swapchain->createFramebuffers(renderPass->getRenderPass());
        renderer->Resize();
    }

    return !window.shouldClose();
}

void Engine::Render(std::vector<Mesh*>& meshes) {
try {
        glm::mat4 currentViewMatrix = std::visit([](auto& cam) { 
            return cam.GetViewMatrix(); 
        }, activeCamera); 

        glm::mat4 currentProjMatrix = std::visit([](auto& cam) { 
            return cam.GetProjectionMatrix(); 
        }, activeCamera);

        renderer->Draw(*pipeline, meshes, currentViewMatrix, currentProjMatrix);
        
    } catch (const std::exception& e) {
        std::cerr << "Render error: " << e.what() << std::endl;
    }
}