#version 450

layout(location = 0) in vec3 inPosition;

layout(location = 1) in vec3 inColor;


layout(location = 2) in vec3 instancePos;

layout(location = 3) in vec3 instanceColor;

layout(binding = 0) uniform UniformBufferObject {
    mat4 model;
    mat4 view;
    mat4 proj;
} ubo;

layout(location = 0) out vec3 fragColor;
layout(location = 1) out vec2 outWorldPos;

void main() {
    vec3 finalPos = inPosition + instancePos;
    gl_Position = ubo.proj * ubo.view * ubo.model * vec4(finalPos, 1.0);
    
    outWorldPos = finalPos.xy; 
    fragColor = instanceColor;
}