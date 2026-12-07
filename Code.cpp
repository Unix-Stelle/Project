#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
using namespace std;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT= 600;

int main() {
    // * Initialises glfw and sets configs * // 
    glfwInit(); // * Initialises glfw
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // * Major version (3.0) * //
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3); // * Minor version (3.3) * //
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    // * Window Creation * //
    GLFWwindow* window = glfwCreateWindow(800, 600, "Test", NULL, NULL);
    if (window = NULL) {
        cout << "Failed to create window";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFrameBufferSizeCallback(window, framebuffer_size_callback);

    // * load OpenGL pointers * //
    if (!gladLoaderGLLoader((GLADloadproc)glfwGetProcAddress)) {
        cout "Failed to initialise GLAD";
        return -1;
    }

    // * Render loop * //
    while (!glfwSetWindowShouldClose(window)) {
        processInput(window); // * Takes an input * //

        // * Renders * //
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // * Swap buffers and poll IO events (keys pressed/released, mouse moved etc.) * //
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow *window) {
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}

void framebuffer_sizw_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height); // * First 2 params for bottom left corner of window
}