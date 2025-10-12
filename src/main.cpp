#include <SDL2/SDL.h>
#include <iostream>
#include <glad/glad.h>

// Global Variables

int gScreenWidth = 640;
int gScreenHeight = 480;
SDL_Window *gWindow = nullptr;
SDL_GLContext gContext = nullptr;
bool gQuit = false;

void GetOpenGLVersionInfo();
void InitializeProgram();
void Input();
void PreDraw();
void Draw();
void MainLoop();
void CleanupProgram();

int main(int argc, char *argv[]) // Use the expected signature
{
    InitializeProgram();
    MainLoop();
    CleanupProgram();
    return 0;
}

void GetOpenGLVersionInfo()
{
    std::cout << "Vendor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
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
                               0,
                               0,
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
}

void Draw()
{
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
    SDL_GL_DeleteContext(gContext);
    SDL_DestroyWindow(gWindow);
    SDL_Quit();
}