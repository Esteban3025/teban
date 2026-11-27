#ifndef Global_H
#define Global_H

#include <Teban/src/tools/CAMERA.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

extern Camera camera;
extern glm::vec3 cameraPos = glm::vec3(0.0f, 0.5f, 3.0f);

extern bool is_wireframe = false, firstMouse = true;
extern bool mouse_capture = true;
extern bool my_tool_active = true;

extern glm::vec3 lightPos(1.2f, 1.0f, 2.0f);
extern glm::vec3 lightColor = glm::vec3(0.5f, 0.5f, 0.5f);
extern glm::vec3 directionalLightDirection = glm::vec3(-0.2f, -1.0f, -0.3f);

extern float floorSize = 10.0f*3;
extern glm::vec3 floorPosition = glm::vec3(0.0f, -0.510f, 0.0f);

extern const unsigned int screenWidth = 800, screenHeight = 600;
extern const unsigned int fullscreenWidth = 1920, fullscreenHeight = 1080;

extern float lastX = fullscreenWidth / 2.0f;
extern float lastY = fullscreenHeight / 2.0f;

#endif // !Global_H

