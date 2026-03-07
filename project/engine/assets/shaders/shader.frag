#version 450

layout(location = 0) in vec3 fragColor; 
layout(location = 1) in vec2 inWorldPos;

layout(location = 0) out vec4 outColor;

void main() {
    if (fragColor.r < 0.0) {
        vec3 bgColor = vec3(0.15, 0.15, 0.15);
        vec3 gridColor = vec3(0.0, 0.0, 0.0);
        
        float gridStep = 16.0;
        float lineThickness = 2.0;
        float blur = 0.02;
        
        vec2 gridPos = fract(inWorldPos / gridStep);
        vec2 distToEdge = abs(gridPos - 0.5);
        
        float normalizedLineHalfWidth = (lineThickness / 2.0) / gridStep;
        float lineStart = 0.5 - normalizedLineHalfWidth;
        
        vec2 gridLines = smoothstep(lineStart - blur, lineStart + blur, distToEdge);
        
        float lineIntensity = max(gridLines.x, gridLines.y);
        
        outColor = vec4(mix(bgColor, gridColor, lineIntensity), 1.0);
    } 
    else {
        outColor = vec4(fragColor, 1.0);
    }
}