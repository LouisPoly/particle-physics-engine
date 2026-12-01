#version 450 core

layout(location = 0) in vec2 aQuadPos;
layout(location = 1) in vec4 aInstancePosRadius; // xyz = world pos, w = radius
layout(location = 2) in vec4 aInstanceColor;

uniform mat4 uViewProj;
uniform vec3 uCameraRight;
uniform vec3 uCameraUp;

out vec2 vUv;
out vec4 vColor;

void main() {
    vec3 worldCenter = aInstancePosRadius.xyz;
    float radius = aInstancePosRadius.w;

    vec3 vertexPos = worldCenter
        + uCameraRight * (aQuadPos.x * radius)
        + uCameraUp * (aQuadPos.y * radius);

    gl_Position = uViewProj * vec4(vertexPos, 1.0);
    vUv = aQuadPos * 0.5 + 0.5;
    vColor = aInstanceColor;
}
