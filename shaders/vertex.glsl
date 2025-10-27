#version 410 core
layout (location = 0) in vec4 position;  // Vertex position
layout (location = 1) in vec3 color;     // Vertex color
out vec3 vertexColor;                    // Pass color to fragment shader
void main()
{
    gl_Position = position;
    vertexColor = color;
}