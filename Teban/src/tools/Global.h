#ifndef Global_H
#define Global_H

#include <Teban/src/tools/CAMERA.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

extern Camera camera;
extern bool is_wireframe = false, firstMouse = true;
extern bool mouse_capture = true;
extern glm::vec3 lightPos(1.2f, 1.0f, 2.0f);

extern const unsigned int screenWidth = 800, screenHeight = 600;
extern const unsigned int fullscreenWidth = 1920, fullscreenHeight = 1080;

extern float lastX = fullscreenWidth / 2.0f;
extern float lastY = fullscreenHeight / 2.0f;

#endif // !Global_H

