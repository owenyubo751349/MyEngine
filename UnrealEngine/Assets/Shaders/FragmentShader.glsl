#version 330 core
in vec3 vColor;
out vec4 FragColor;
in vec2 vUV;
uniform sampler2D brickTexture;
void main() {
    vec4 texColor = texture(brickTexture, vUV);
    FragColor = texColor;
}
