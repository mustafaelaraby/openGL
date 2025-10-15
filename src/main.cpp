#include <SDL2/SDL.h>
#include <iostream>
#include <glad/glad.h>
#include <vector>
#include <string>
#include <fstream>

// Global Variables
int gScreenWidth = 640;
int gScreenHeight = 480;
SDL_Window *gWindow = nullptr;
SDL_GLContext gContext = nullptr;
bool gQuit = false;
GLuint vao = 0;
GLuint vbo = 0;
GLuint gGraphicsPipelineShaderProgram = 0;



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
    VertexSpecification();      // Added: Create vertex data
    CreateGraphicsPipeline();   // Added: Create shader pipeline
    MainLoop();
    CleanupProgram();
    return 0;
}

std::string loadShaderSourceFromFile(const std::string &filePath)
{

    // read shader code from file line by line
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
    GLuint ShaderObject;
    if(type == GL_VERTEX_SHADER)
    {
        ShaderObject = glCreateShader(GL_VERTEX_SHADER);
    }
    else if(type == GL_FRAGMENT_SHADER)
    {
        ShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
    }
    else
    {
        std::cout << "Unknown shader type" << std::endl;
    }

    const char *shaderSource = source.c_str();
    glShaderSource(ShaderObject, 1, &shaderSource, nullptr);
    glCompileShader(ShaderObject);
    
    // Check compilation status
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

    // Check linking status
    GLint success;
    glGetProgramiv(ProgramObject, GL_LINK_STATUS, &success);
    if (!success)
    {
        GLchar infoLog[512];
        glGetProgramInfoLog(ProgramObject, 512, nullptr, infoLog);
        std::cout << "Program linking failed: " << infoLog << std::endl;
    }

    // validate program
    glValidateProgram(ProgramObject);

    // Clean up shaders (they're linked into the program now)
    glDeleteShader(myVertexShader);
    glDeleteShader(myFragmentShader);

    return ProgramObject;
}

void CreateGraphicsPipeline()
{
    // load shader source code from files
    std::string vertexShaderSource = loadShaderSourceFromFile("shaders/vertex.glsl");
    std::string fragmentShaderSource = loadShaderSourceFromFile("shaders/fragment.glsl");
    gGraphicsPipelineShaderProgram = createShaderProgram(vertexShaderSource, fragmentShaderSource);
}

void GetOpenGLVersionInfo()
{
    std::cout << "Vendor:   "   << glGetString(GL_VENDOR)                   << std::endl;
    std::cout << "Renderer: "   << glGetString(GL_RENDERER)                 << std::endl;
    std::cout << "Version:  "   << glGetString(GL_VERSION)                  << std::endl;
    std::cout << "GLSL:     "   << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
}

void VertexSpecification()
{
    // Define the vertex data
    // lives on the CPU.
    std::vector<GLfloat> vertexPositions = {
        // x,    y,    z
        -0.8f, -0.8f, 0.0f,                   // Bottom-left
        0.8f , -0.8f, 0.0f,                   // Bottom-right
        0.0f ,  0.8f, 0.0f                    // Top-center
    };

    // Create VAO
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    // Create VBO
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 vertexPositions.size() * sizeof(GLfloat),
                 vertexPositions.data(),
                 GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void *)0);
    
    glBindVertexArray(0);
    glDisableVertexAttribArray(0);
}

void InitializeProgram()
{
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cout << "SDL could not initialize! SDL_Error: "
                  << SDL_GetError() << std::endl;
        exit(1);
    }

    // Use OpenGL 4.1 core profile
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    // Create window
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

    // Create context
    gContext = SDL_GL_CreateContext(gWindow);
    if (gContext == nullptr)
    {
        std::cout << "OpenGL context could not be created! SDL_Error: "
                  << SDL_GetError() << std::endl;
        exit(1);
    }

    // Initialize GLAD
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
}

void PreDraw()
{
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glViewport(0, 0, gScreenWidth, gScreenHeight);  // Fixed: Start at (0,0)
    glClearColor(1.0f, 1.0f, 0.0f, 5.0f);           // Fixed: Alpha to 5.0
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);                   // Added: Actually clear the buffer

    glUseProgram(gGraphicsPipelineShaderProgram);
}

void Draw()
{
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glDrawArrays(GL_TRIANGLES, 0, 3);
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
    // Clean up OpenGL resources
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteProgram(gGraphicsPipelineShaderProgram);
    
    SDL_GL_DeleteContext(gContext);
    SDL_DestroyWindow(gWindow);
    SDL_Quit();
}