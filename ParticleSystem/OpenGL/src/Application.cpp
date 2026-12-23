#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <gtc/type_ptr.hpp>

#include <algorithm>
#include <cstdlib>
#include <fstream>

#include "Camera.h"
#include "ParticleSystem.h"
#include "Random.h"
#include "Utils.h"

GLFWwindow* window;
static Camera camera;
int mViewProjUniform;
int viewportHeightUniform;

bool createWindow()
{
    window = glfwCreateWindow(800, 600, "Particle fire", NULL, NULL);

    if (!window)
    {
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    return true;
}

bool initializeOpenGL()
{
    // Initialize the GLFW library 
    if (!glfwInit())
        return false;

    // Create the window
    if (!createWindow())
        return false;
    
    // Initialize the GLEW library
    GLenum glewError = glewInit();

    if (glewError != GLEW_OK)
    {
        fprintf(stderr, "Error: %s\n", glewGetErrorString(glewError));

        glfwTerminate();
        exit(EXIT_FAILURE);
    }
    return true;
}

void draw()
{
    /* Render here */
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    // Keep the 4:3 picture centred when the window is resized
    const int viewHeight = std::min(height, width * 3 / 4);
    const int viewWidth = viewHeight * 4 / 3;
    glViewport((width - viewWidth) / 2, (height - viewHeight) / 2, viewWidth, viewHeight);
    glClear(GL_COLOR_BUFFER_BIT);

    glUniformMatrix4fv(mViewProjUniform, 1, GL_FALSE, glm::value_ptr(camera.GetViewProjection()));
    glUniform1f(viewportHeightUniform, (float)viewHeight);

    ParticleSystem::Draw();

    /* Swap front and back buffers */
    glfwSwapBuffers(window);

    /* Poll for and process events */
    glfwPollEvents();
}

void update(double deltaTime)
{
    // radians per second, so the speed does not depend on the frame rate
    const float rotation = 1.5f * (float)deltaTime;

    if (glfwGetKey(window, GLFW_KEY_W))
    {
        camera.Rotate(0.f, rotation);
    }
	if (glfwGetKey(window, GLFW_KEY_S))
    {
        camera.Rotate(0.f, -rotation);
    }
    if (glfwGetKey(window, GLFW_KEY_A))
    {
        camera.Rotate(rotation, 0.f);
    }
    if (glfwGetKey(window, GLFW_KEY_D))
    {
        camera.Rotate(-rotation, 0.f);
    }

    ParticleSystem::Update(deltaTime);
}

void loop()
{
    double prevTime = glfwGetTime();
    while (!glfwWindowShouldClose(window))
    {
        double time = glfwGetTime();
        double dt = time - prevTime;
        prevTime = time;

        // A long pause, such as dragging the window, should not make the fire jump
        update(std::min(dt, 0.05));
        draw();
    }
}


int main(void)
{
    if (!initializeOpenGL())
        return EXIT_FAILURE;

    Utils::ShaderProgramSource source = Utils::ParseShader("res/shaders/Basic.shader");
	unsigned int shader = Utils::CreateShader(source.VertexSource, source.FragmentSource);
    glUseProgram(shader);

    mViewProjUniform = glGetUniformLocation(shader, "mViewProj");
    viewportHeightUniform = glGetUniformLocation(shader, "viewportHeight");

    glClearColor(0.02f, 0.015f, 0.02f, 1.f);

    // The vertex shader sets the point size, the fragment shader draws inside the point
    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_POINT_SPRITE);

    // Additive blending: overlapping flames get brighter and need no sorting
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);

    Random::Init();
    // Start with a burning fire instead of an empty screen
    for (int i = 0; i < 120; i++)
        ParticleSystem::Update(1. / 60.);

    loop();

    glDeleteProgram(shader);
    glfwTerminate();
    return 0;
}
