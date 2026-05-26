#ifndef CAMERA_H
#define CAMERA_H



#include <cglm/cglm.h>
#include <string.h>
#include <math.h>
#include <OpenGL/gl3.h>
#include <GLFW/glfw3.h>


#define YAW -90.0f
#define PITCH 0.0f
#define SPEED 2.5f
#define SENSITIVITY 0.1f
#define ZOOM 45.0f
#define WORLD_UP (const vec3){0, 1, 0}

// const float YAW         = -90.0;
// const float PITCH       = 0.0;
// const float SPEED       = 2.5;
// const float SENSITIVITY = 0.1;
// const float ZOOM        = 45.0;

// const vec3 WORLD_UP     = {0, 1, 0};


enum Camera_movement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    DOWN
};



typedef struct {
    vec3 pos;
    vec3 front;
    vec3 up;
    vec3 right;
    
    float yaw;
    float pitch;

    float movementSpeed;
    float zoom;
    float mouseSensitivity;
} Camera;

void cam_updateCamVectors(Camera* p_cam);
void cam_initCam(Camera* p_cam, vec3 Pos, vec3 Front, vec3 Up);
void cam_getViewMatrix(Camera* p_cam, mat4 dest);
void cam_processKeyboard(Camera* p_cam, enum Camera_movement dir, float delta_time);
void cam_processMouseMovement(Camera* p_cam, float xOff, float yOff, GLboolean constrainPitch);
void processMouseScroll(Camera* p_cam, float yoffset);
void cam_updateCamVectors(Camera* p_cam);


#endif
