#version 410 core
layout (location = 0) in vec3 position;  // Vertex position
layout (location = 1) in vec3 color;     // Vertex color
out vec3 vertexColor;                    // Pass color to fragment shader

uniform float uOffset; // Uniform variable for offset

void main()
{
    vertexColor = color;
    gl_Position = vec4(position.x, position.y + uOffset, position.z, 1.0);
}