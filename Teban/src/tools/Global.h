#ifndef Global_H
#define Global_H

#include <Teban/src/tools/CAMERA.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

extern glm::vec3 clearColor = glm::vec3(0.0f, 0.0f, 0.0f);

extern Camera camera;
extern glm::vec3 cameraPos = glm::vec3(0.0f, 0.5f, 3.0f);

extern bool is_wireframe = false, firstMouse = true;
extern bool mouse_capture = true;
extern bool my_tool_active = true;

extern float floorSize = 10.0f*3;
extern glm::vec3 floorPosition = glm::vec3(0.0f, -0.510f, 0.0f);

extern const unsigned int screenWidth = 800, screenHeight = 600;
extern const unsigned int fullscreenWidth = 1920, fullscreenHeight = 1080;

extern float lastX = fullscreenWidth / 2.0f;
extern float lastY = fullscreenHeight / 2.0f;


extern glm::vec3 lightPos(1.2f, 1.0f, 2.0f);
extern glm::vec3 lightColor = glm::vec3(0.5f, 0.5f, 0.5f);

// directional light
extern glm::vec3 directionalLightDirection = glm::vec3(-0.2f, -1.0f, -0.3f);
extern glm::vec3 dirLightAmbient =  glm::vec3(0.05f, 0.05f, 0.05f);
extern glm::vec3 dirLightDiffuse = glm::vec3(0.4f, 0.4f, 0.4f);
extern glm::vec3 dirLightSpecular = glm::vec3(0.5f, 0.5f, 0.5f);
// Points Lights
glm::vec3 pointLightPositions[] = {
        glm::vec3(12.0f,  0.0f,  0.0f),
        glm::vec3(-12.0f, 0.0f, 0.0f),
        glm::vec3(0.0f,  0.0f, -12.0f),
        glm::vec3(0.0f,  0.0f, 12.0f)
};

glm::vec3 pointLightAmbients[] = {
        glm::vec3(0.5f, 0.5f, 0.5f),
        glm::vec3(0.5f, 0.5f, 0.5f),
        glm::vec3(0.5f, 0.5f, 0.5f),
        glm::vec3(0.5f, 0.5f, 0.5f),
};

glm::vec3 pointLightDiffuse[] = {
        glm::vec3(0.8f, 0.8f, 0.8f),
        glm::vec3(0.8f, 0.8f, 0.8f),
        glm::vec3(0.8f, 0.8f, 0.8f),
        glm::vec3(0.8f, 0.8f, 0.8f),
};

glm::vec3 pointLightSpecular[] = {
        glm::vec3(0.5f, 0.5f, 0.5f),
        glm::vec3(0.5f, 0.5f, 0.5f),
        glm::vec3(0.5f, 0.5f, 0.5f),
        glm::vec3(0.5f, 0.5f, 0.5f),
};

// SpotLight
extern glm::vec3 spotLightAmbient = glm::vec3(0.0f, 0.0f, 0.0f);
extern glm::vec3 spotLightDiffuse = glm::vec3(1.0f, 1.0f, 1.0f);
extern glm::vec3 spotLightSpecular = glm::vec3(1.0f, 1.0f, 1.0f);
extern float spotLightConstant = 1.0f;
extern float spotLightLinear = 0.09f;
extern float spotLightQuadratic = 0.032f;
extern float spotLightCutOff = 12.5f;
extern float spotLightOuterCutOff = 15.0f;
 
//ourShader.setVec3("spotLight.ambient", 0.0f, 0.0f, 0.0f);
//ourShader.setVec3("spotLight.diffuse", 1.0f, 1.0f, 1.0f);
//ourShader.setVec3("spotLight.specular", 1.0f, 1.0f, 1.0f);
//ourShader.setFloat("spotLight.constant", 1.0f);
//ourShader.setFloat("spotLight.linear", 0.09f);
//ourShader.setFloat("spotLight.quadratic", 0.032f);
//ourShader.setFloat("spotLight.cutOff", glm::cos(glm::radians(12.5f)));
//ourShader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(15.0f)));

#endif // !Global_H

