#version 410 core
in vec3 vertexColor;    // Receive color from vertex shader
out vec4 color;         // Output color

void main()
{
    color = vec4(vertexColor.r, vertexColor.g, vertexColor.b, 1.0f);  // Use interpolated vertex color, set alpha to 1.0
}