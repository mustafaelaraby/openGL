#version 410 core
layout (location = 0) in vec3 position;  // Vertex position
layout (location = 1) in vec3 color;     // Vertex color
out vec3 vertexColor;                    // Pass color to fragment shader

// Uniform variable for model matrix
uniform mat4 uModelMatrix;

void main()
{
    vertexColor = color;
    vec4 newPosition = uModelMatrix * vec4(position, 1.0);
    gl_Position = vec4(newPosition.x, newPosition.y, newPosition.z, 1.0);
}