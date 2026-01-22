#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 vertexColor;
layout(location = 2) in vec2 uv;
uniform mat4 uModelMatrix;
uniform mat4 uView;
uniform mat4 uProjection;
out vec3 vColor;
out vec2 vUV;
void main() {
    vUV=uv;
    gl_Position = uProjection * uView * uModelMatrix * vec4(position, 1.0);
    vColor = vertexColor;
    }