#version 450

// Входы (Vertex Buffer)
layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;

layout(location = 2) in vec3 instancePos;
layout(location = 3) in vec3 instanceColor;

// Входы (Uniform Buffer) - Наш UBO
layout(binding = 0) uniform UniformBufferObject {
    mat4 model;
    mat4 view;
    mat4 proj;
} ubo;

// Выходы
layout(location = 0) out vec3 fragColor;

void main() {

    //float xPos = float(gl_InstanceIndex % 100) * 0.22 - 11.0;
    //float yPos = float(gl_InstanceIndex / 100) * 0.22 - 11.0;
    
    //vec2 fakeInstancePos = vec2(xPos, yPos);
    
    // Используем fakeInstancePos вместо instancePos из буфера
    //vec2 finalPos = inPosition + fakeInstancePos;
    
    vec3 finalPos = inPosition + instancePos;
    // Умножаем: Proj * View * Model * Position
    gl_Position = ubo.proj * ubo.view * ubo.model * vec4(finalPos, 1.0);    //fragColor = vec3(1.0, 0.0, 0.0);
    fragColor = instanceColor;
}