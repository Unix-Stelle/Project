#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <imgui.h>

#include <iostream>

using namespace std;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

// TODO: Make these settings changeable later in menu
bool IsFullScreen = false; 
unsigned int SCR_WIDTH = 960;
unsigned int SCR_HEIGHT = 540;

// * Process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
void processInput(GLFWwindow *window) {
    static bool f11WasPressed = false;
    bool f11IsPressed = glfwGetKey(window, GLFW_KEY_F11) == GLFW_PRESS;

    // * Quit program
    if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }

    // TODO: OPEN MENU
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        
    }

    if (f11IsPressed && !f11WasPressed) {
        if (glfwGetWindowMonitor(window) == nullptr) {
            GLFWmonitor* monitor = glfwGetPrimaryMonitor();
            const GLFWvidmode* mode = glfwGetVideoMode(monitor);
            glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
        } else {
            glfwSetWindowMonitor(window, nullptr, 100, 100, 800, 600, 0);
        }
    }
    f11WasPressed = f11IsPressed;
}

// * Whenever the window size changed (by OS or user resize) this callback function executes
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    // * make sure the viewport matches the new window dimensions; note that width and height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

int main() {
    // * Initialize and configure
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // * glfw window creation
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Gandere Sim", NULL, NULL);
    if (window == NULL) {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // * Load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        return -1;
    }

    // * render loop
    while (!glfwWindowShouldClose(window)) {
        // * Input
        processInput(window);

        // * Render
        glClearColor(0.4f, 0.0f, 0.75f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // * Swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // * Terminate, clearing all previously allocated GLFW resources.
    glfwTerminate();
    return 0;
}