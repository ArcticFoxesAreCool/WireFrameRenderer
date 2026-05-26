#ifndef SHADER_HEADER
#define SHADER_HEADER

#include <OpenGL/gl3.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
// #include <stdbool.h>
#include <math.h>

#include <cglm/cglm.h>
#include "modelLoading.h"

// #include "stb_image.h"

typedef unsigned int Shader;
typedef unsigned int uint;

char* shader_to_string(const char* path);

Shader make_shader(const char* vertex_path, const char* fragment_path);

void use_shader(Shader shade);


void setBool(Shader shade, const char* name, bool value);
void setInt(Shader shade, const char* name, int value);
void setFloat(Shader shade, const char* name, float value);

void setDistanceScalingConstant(Shader shade, const Shape* p_shape, float diameter_scale, float model_scale);

#endif