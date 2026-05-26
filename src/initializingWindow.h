
#ifndef INIT_WINDOW_H
#define INIT_WINDOW_H


#include <OpenGL/gl3.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include "camera.h"




GLFWwindow* window_setup(int width, int height, const char* name, bool fullscreen);
void framebuffer_size_callback(__unused GLFWwindow* win, int width, int height);
void process_input(GLFWwindow* win);
void mouse_callback(__unused GLFWwindow* win, double xPos, double yPos);
void scroll_callback(__unused GLFWwindow* win, __unused double xOff, double yOff);


#endif
