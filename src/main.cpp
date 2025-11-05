#include <vector>
#include <string>
#include <fstream>
#include <iostream>


#include <SDL2/SDL.h>
#include <glad/glad.h>
#define GLM_ENABLE_EXPERIMENTAL   // <--- ADD THIS LINE FIRST

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtx/string_cast.hpp>  // Now safe to include

#include "./Camera/Camera.h"




// Global Variables
int gScreenWidth = 640;
int gScreenHeight = 480;
SDL_Window *gWindow = nullptr;
SDL_GLContext gContext = nullptr;
bool gQuit = false;

// OpenGL related variables
// Vertex Array Object
GLuint vao = 0;

// Vertex Buffer Objects
GLuint vbo = 0;  // For positions

// Index Buffer Object
GLuint ibo = 0;

// Shader Program
GLuint gGraphicsPipelineShaderProgram = 0;

float g_uOffset = -2.0f;
float g_uRotate = 0.0f;
float g_uScale = 0.5f;


Camera g_Camera;
float g_CameraSpeed = 0.0f;

static void ClearAllErrors();
static bool GLCheckErrorStatus(const char *function, const char *file, int line);
std::string loadShaderSourceFromFile(const std::string &filePath);
GLuint compileShader(GLenum type, const std::string &source);
GLuint createShaderProgram(const std::string &vertexShaderSource, const std::string &fragmentShaderSource);
void CreateGraphicsPipeline();
void GetOpenGLVersionInfo();
void VertexSpecification();
void InitializeProgram();
void Input();
void PreDraw();
void Draw();
void MainLoop();
void CleanupProgram();

int main(int argc, char *argv[])
{

    InitializeProgram();
    VertexSpecification();
    CreateGraphicsPipeline();
    MainLoop();
    CleanupProgram();
    return 0;
}

void ClearAllErrors()
{
    while (glGetError() != GL_NO_ERROR);

}

bool GLCheckErrorStatus(const char *function, const char *file, int line)
{
    while (GLenum error = glGetError())
    {
        std::cout << "[OpenGL Error] (" << error << "): "
                  << function << " " << file << ":" << line << std::endl;
        return true;
    }
    return false;

}

#define GLCall(x) ClearAllErrors(); x; GLCheckErrorStatus(#x, __FILE__, __LINE__)

std::string loadShaderSourceFromFile(const std::string &filePath)
{
    std::ifstream shaderFile(filePath);
    if (!shaderFile.is_open())
    {
        std::cout << "Failed to open shader file: " << filePath << std::endl;
        exit(1);
    }
    std::string shaderCode = "";
    std::string line = "";
    while (std::getline(shaderFile, line))
    {
        shaderCode += line + "\n";
    }
    shaderFile.close();
    return shaderCode;
}

GLuint compileShader(GLenum type, const std::string &source)
{
    GLuint ShaderObject = glCreateShader(type);
    const char *shaderSource = source.c_str();
    glShaderSource(ShaderObject, 1, &shaderSource, nullptr);
    glCompileShader(ShaderObject);

    GLint success;
    glGetShaderiv(ShaderObject, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        GLchar infoLog[512];
        glGetShaderInfoLog(ShaderObject, 512, nullptr, infoLog);
        std::cout << "Shader compilation failed: " << infoLog << std::endl;
    }

    return ShaderObject;
}

GLuint createShaderProgram(const std::string &vertexShaderSource, const std::string &fragmentShaderSource)
{
    GLuint ProgramObject = glCreateProgram();
    GLuint myVertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint myFragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    glAttachShader(ProgramObject, myVertexShader);
    glAttachShader(ProgramObject, myFragmentShader);
    glLinkProgram(ProgramObject);

    GLint success;
    glGetProgramiv(ProgramObject, GL_LINK_STATUS, &success);
    if (!success)
    {
        GLchar infoLog[512];
        glGetProgramInfoLog(ProgramObject, 512, nullptr, infoLog);
        std::cout << "Program linking failed: " << infoLog << std::endl;
    }

    glValidateProgram(ProgramObject);
    glDeleteShader(myVertexShader);
    glDeleteShader(myFragmentShader);
    return ProgramObject;
}

void CreateGraphicsPipeline()
{
    std::string vertexShaderSource = loadShaderSourceFromFile("shaders/vertex.glsl");
    std::string fragmentShaderSource = loadShaderSourceFromFile("shaders/fragment.glsl");
    gGraphicsPipelineShaderProgram = createShaderProgram(vertexShaderSource, fragmentShaderSource);
}

void GetOpenGLVersionInfo()
{
    std::cout << "Vendor:   " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "Version:  " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL:     " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
}

void VertexSpecification()
{
    std::vector<GLfloat> vertexData = {
        // Positions           // Colors
        -0.5f, -0.5f, 0.0f,    1.0f, 0.0f, 0.0f,  // 0: Bottom-left  (Red)
         0.5f, -0.5f, 0.0f,    0.0f, 1.0f, 0.0f,  // 1: Bottom-right (Green)
         0.5f,  0.5f, 0.0f,    0.0f, 0.0f, 1.0f,  // 2: Top-right    (Blue)
        -0.5f,  0.5f, 0.0f,    0.0f, 0.0f, 1.0f,  // 3: Top-left     (Blue)
    };

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    // --- VBO ---
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 vertexData.size() * sizeof(GLfloat),
                 vertexData.data(),
                 GL_STATIC_DRAW);

    // --- IBO (FIXED ORDER!) ---
    const std::vector<GLuint> indexData = {0, 1, 2,  2, 3, 0};

    glGenBuffers(1, &ibo);                    // Generate first
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo); // Bind it
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 indexData.size() * sizeof(GLuint),
                 indexData.data(),
                 GL_STATIC_DRAW);

    // --- Vertex Attributes ---
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(3 * sizeof(GLfloat)));

    glBindVertexArray(0);
}

void InitializeProgram()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cout << "SDL could not initialize! SDL_Error: "
                  << SDL_GetError() << std::endl;
        exit(1);
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    gWindow = SDL_CreateWindow("SDL Tutorial",
                               50,
                               50,
                               gScreenWidth,
                               gScreenHeight,
                               SDL_WINDOW_OPENGL);
    if (gWindow == nullptr)
    {
        std::cout << "Window could not be created! SDL_Error: "
                  << SDL_GetError() << std::endl;
        exit(1);
    }

    gContext = SDL_GL_CreateContext(gWindow);
    if (gContext == nullptr)
    {
        std::cout << "OpenGL context could not be created! SDL_Error: "
                  << SDL_GetError() << std::endl;
        exit(1);
    }

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        exit(1);
    }

    GetOpenGLVersionInfo();
}

void Input()
{
    SDL_Event e;
    while (SDL_PollEvent(&e) != 0)
    {
        if (e.type == SDL_QUIT)
        {
            std::cout << "User requested quit." << std::endl;
            gQuit = true;
        }
    }


        g_CameraSpeed = 0.1f;

    // retrieve Keyboard state
    const Uint8* state = SDL_GetKeyboardState(NULL);
    if (state[SDL_SCANCODE_UP])
    {
        g_Camera.move_forward(g_CameraSpeed);
        std::cout << "Camera Eye: " << glm::to_string(g_Camera.eye()) << std::endl;
        // g_uOffset += 0.001f;
        // std::cout << "Offset: " << g_uOffset << std::endl;
    }

    if (state[SDL_SCANCODE_DOWN])
    {
        g_Camera.move_backward(g_CameraSpeed);
        std::cout << "Camera Eye: " << glm::to_string(g_Camera.eye()) << std::endl;
        // g_uOffset -= 0.001f;
        // std::cout << "Offset: " << g_uOffset << std::endl;
    }
    if (state[SDL_SCANCODE_LEFT])
    {
        g_Camera.move_left(g_CameraSpeed);
        std::cout << "Camera Eye: " << glm::to_string(g_Camera.eye()) << std::endl;
        // g_uRotate -= 0.1f;
        // std::cout << "Rotate: " << g_uRotate << std::endl;
    }

    if (state[SDL_SCANCODE_RIGHT])
    {
        g_Camera.move_right(g_CameraSpeed);
        std::cout << "Camera Eye: " << glm::to_string(g_Camera.eye()) << std::endl;
        // g_uRotate += 0.1f;
        // std::cout << "Rotate: " << g_uRotate << std::endl;
    }
    

}

void PreDraw()
{
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glViewport(0, 0, gScreenWidth, gScreenHeight);
    glClearColor(1.0f, 1.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(gGraphicsPipelineShaderProgram);

            g_uRotate -= 0.01f;
        std::cout << "Rotate: " << g_uRotate << std::endl;

    // create model matrix
    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, g_uOffset));

    // rotate
    model = glm::rotate(model, glm::radians(g_uRotate), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(g_uScale,g_uScale,g_uScale));
    // Update uniform
    GLint uModelMatrixLocation = glGetUniformLocation(gGraphicsPipelineShaderProgram, "uModelMatrix");
    if(uModelMatrixLocation >= 0)
    {
        glUniformMatrix4fv(uModelMatrixLocation, 1, GL_FALSE, &model[0][0]);
    }
    else
    {
        std::cout << "Could not find uniform location for 'uModelMatrix'" << std::endl;
        exit(EXIT_FAILURE);
    }


    glm::mat4 view = g_Camera.GetViewMatrix();
    GLint uViewMatrixLocation = glGetUniformLocation(gGraphicsPipelineShaderProgram, "uViewMatrix");
    if(uViewMatrixLocation >= 0)
    {
        glUniformMatrix4fv(uViewMatrixLocation, 1, GL_FALSE, &view[0][0]);
    }
    else
    {
        std::cout << "Could not find uniform location for 'uViewMatrix'" << std::endl;
        exit(EXIT_FAILURE);
    }

    // create perspective projection matrix
    glm::mat4 perspective = glm::perspective(glm::radians(45.0f),
                                             static_cast<float>(gScreenWidth) / static_cast<float>(gScreenHeight),
                                             0.1f,
                                             10.0f);

    // Update uniform
    GLint uProjectionMatrixLocation = glGetUniformLocation(gGraphicsPipelineShaderProgram, "uProjectionMatrix");
    if(uProjectionMatrixLocation >= 0)
    {
        glUniformMatrix4fv(uProjectionMatrixLocation, 1, GL_FALSE, &perspective[0][0]);
    }
    else
    {
        std::cout << "Could not find uniform location for 'uProjectionMatrix'" << std::endl;
        exit(EXIT_FAILURE);
    }
}

void Draw()
{
    glBindVertexArray(vao);
    // glDrawArrays(GL_TRIANGLES, 0, 6);
   glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void MainLoop()
{
    while (!gQuit)
    {
        Input();
        PreDraw();
        Draw();
        SDL_GL_SwapWindow(gWindow);
    }
}

void CleanupProgram()
{
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteProgram(gGraphicsPipelineShaderProgram);
    SDL_GL_DeleteContext(gContext);
    SDL_DestroyWindow(gWindow);
    SDL_Quit();
}
