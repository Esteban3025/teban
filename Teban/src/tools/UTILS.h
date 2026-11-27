#ifndef UTILS_h
#define UTILS_h
#include <GLFW/glfw3.h>
#include <Teban/src/tools/Global.h>

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

void processInput(GLFWwindow* window, float deltaTime)
{
    const float lightPosVelocity = 2.5f * deltaTime;
    bool canFly = false;

    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
    {
        if (canFly) {
            canFly = false;
        }
        else {
            canFly = true;
        }
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime, canFly);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime, canFly);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime, canFly);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime, canFly);

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        lightPos.z -= lightPosVelocity;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        lightPos.z += lightPosVelocity;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        lightPos.x -= lightPosVelocity;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        lightPos.x += lightPosVelocity;
    if (glfwGetKey(window, GLFW_KEY_B))
        lightPos.y -= lightPosVelocity;
    if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS)
        lightPos.y += lightPosVelocity;
        

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_F1) == GLFW_PRESS)
    {
        if (mouse_capture)
        {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            mouse_capture = false;
        }
        else if (!mouse_capture)
        {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
            mouse_capture = true;
        }
        
    }
        

    if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS)
    {
        bool is_fullScreen = ((glfwGetWindowMonitor(window) != nullptr));

        /*std::cout << std::boolalpha;
        std::cout << "Esto es fullScreen: " << is_fullScreen << "\n";*/

        if (!is_fullScreen) {
            GLFWmonitor* monitor = glfwGetPrimaryMonitor();
            const GLFWvidmode* mode = glfwGetVideoMode(monitor);

            glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
        }
        else {
            glfwSetWindowMonitor(window, nullptr, 100, 100, screenWidth, screenHeight, 0);
        }
    }

    if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS)
    {
        if (!is_wireframe) {
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            is_wireframe = true;
        }
        else {
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            is_wireframe = false;
        }
    }

    // Reset positions
    // glm::vec3(0.0f, 0.0f, 3.0f)
    if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS)
    {
        camera.Position = glm::vec3(0.0f, 0.0f, 3.0f);
        camera.Front = glm::vec3(0.0f, 0.0f, -1.0f);
        lightPos = glm::vec3(1.2f, 1.0f, 2.0f);
    }
        
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    if (mouse_capture)
        camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

void printVec3(glm::vec3 vector)
{
    std::cout << "x: " << vector.x << "\n";
    std::cout << "y: " << vector.y << "\n";
    std::cout << "z: " << vector.z << "\n";
}

#endif // !UTILS_h

