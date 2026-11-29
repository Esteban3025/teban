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
    {
        camera.ProcessKeyboard(FORWARD, deltaTime, canFly);
    }
        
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

    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
    {
        if (flashLight) {
            flashLight = false;
        }
        else {
            flashLight = true;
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

void setLightsUniforms(Shader ourShader)
{
    if (flashLight) {
        spotLightConstant = 0.5f;
        spotLightLinear = 0.100f;
    }
    else {
        spotLightConstant = 5.0f;
        spotLightLinear = 5.0f;
    }

    // directional light
    ourShader.setVec3("dirLight.direction", directionalLightDirection);
    ourShader.setVec3("dirLight.ambient", dirLightAmbient);
    ourShader.setVec3("dirLight.diffuse", dirLightDiffuse);
    ourShader.setVec3("dirLight.specular", dirLightSpecular);
    // point light 1
    ourShader.setVec3("pointLights[0].position", pointLightPositions[0]);
    ourShader.setVec3("pointLights[0].ambient", pointLightAmbients[0]);
    ourShader.setVec3("pointLights[0].diffuse", pointLightDiffuse[0]);
    ourShader.setVec3("pointLights[0].specular", pointLightSpecular[0]);
    ourShader.setFloat("pointLights[0].constant", 1.0f);
    ourShader.setFloat("pointLights[0].linear", 0.09f);
    ourShader.setFloat("pointLights[0].quadratic", 0.032f);
    // point light 2
    ourShader.setVec3("pointLights[1].position", pointLightPositions[1]);
    ourShader.setVec3("pointLights[1].ambient", pointLightAmbients[1]);
    ourShader.setVec3("pointLights[1].diffuse", pointLightDiffuse[1]);
    ourShader.setVec3("pointLights[1].specular", pointLightSpecular[1]);
    ourShader.setFloat("pointLights[1].constant", 1.0f);
    ourShader.setFloat("pointLights[1].linear", 0.09f);
    ourShader.setFloat("pointLights[1].quadratic", 0.032f);
    // point light 3
    ourShader.setVec3("pointLights[2].position", pointLightPositions[2]);
    ourShader.setVec3("pointLights[2].ambient", pointLightAmbients[2]);
    ourShader.setVec3("pointLights[2].diffuse", pointLightDiffuse[2]);
    ourShader.setVec3("pointLights[2].specular", pointLightSpecular[2]);
    ourShader.setFloat("pointLights[2].constant", 1.0f);
    ourShader.setFloat("pointLights[2].linear", 0.09f);
    ourShader.setFloat("pointLights[2].quadratic", 0.032f);
    // point light 4
    ourShader.setVec3("pointLights[3].position", pointLightPositions[3]);
    ourShader.setVec3("pointLights[3].ambient", pointLightAmbients[3]);
    ourShader.setVec3("pointLights[3].diffuse", pointLightDiffuse[3]);
    ourShader.setVec3("pointLights[3].specular", pointLightSpecular[2]);
    ourShader.setFloat("pointLights[3].constant", 1.0f);
    ourShader.setFloat("pointLights[3].linear", 0.09f);
    ourShader.setFloat("pointLights[3].quadratic", 0.032f);
    // spotLight
    ourShader.setVec3("spotLight.position", camera.Position);
    ourShader.setVec3("spotLight.direction", camera.Front);
    ourShader.setVec3("spotLight.ambient", spotLightAmbient);
    ourShader.setVec3("spotLight.diffuse", spotLightDiffuse);
    ourShader.setVec3("spotLight.specular", spotLightSpecular);
    ourShader.setFloat("spotLight.constant", spotLightConstant);
    ourShader.setFloat("spotLight.linear", spotLightLinear);
    ourShader.setFloat("spotLight.quadratic", spotLightQuadratic);
    ourShader.setFloat("spotLight.cutOff", glm::cos(glm::radians(spotLightCutOff)));
    ourShader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(spotLightOuterCutOff)));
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
    if (mouse_capture)
        camera.ProcessMouseScroll(static_cast<float>(yoffset));
}



#endif // !UTILS_h

