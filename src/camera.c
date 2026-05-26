
#include "camera.h"


// const float YAW         = -90.0;
// const float PITCH       = 0.0;
// const float SPEED       = 2.5;
// const float SENSITIVITY = 0.1;
// const float ZOOM        = 45.0;

// const vec3 WORLD_UP     = {0, 1, 0};


// static vec3 compFront;
// static vec3 compRight;


void cam_initCam(Camera* p_cam, vec3 Pos, vec3 Front, vec3 Up){
    glm_vec3_copy(Pos, p_cam->pos);
    glm_vec3_copy(Front, p_cam->front);
    glm_vec3_copy(Up, p_cam->up);

    p_cam->yaw = YAW;
    p_cam->pitch = PITCH;
    p_cam->movementSpeed = SPEED;
    p_cam->zoom = ZOOM;
    p_cam->mouseSensitivity = SENSITIVITY;


    // glm_vec3_copy(Front, compFront);

    // glm_vec3_cross(Front,(float*)WORLD_UP, compRight);
    // glm_vec3_normalize(compRight);


    cam_updateCamVectors(p_cam);

}

void cam_getViewMatrix(Camera* p_cam, mat4 dest){
    vec3 center;
    glm_vec3_add(p_cam->pos, p_cam->front, center);

    glm_lookat(p_cam->pos, center, p_cam->up, dest);
}

void cam_processKeyboard(Camera* p_cam, enum Camera_movement dir, float delta_time){
    float velocity = p_cam->movementSpeed * delta_time;

    if (dir == FORWARD){
        vec3 change;
        glm_vec3_scale_as(p_cam->front, velocity, change);
        glm_vec3_add(p_cam->pos, change, p_cam->pos);
    } else if (dir == BACKWARD){
        vec3 change;
        glm_vec3_scale_as(p_cam->front, velocity, change);
        glm_vec3_sub(p_cam->pos, change, p_cam->pos);
    } else if (dir == RIGHT){
        vec3 change;
        glm_vec3_scale_as(p_cam->right, velocity, change);
        glm_vec3_add(p_cam->pos, change, p_cam->pos);
    } else if (dir == LEFT){
        vec3 change;
        glm_vec3_scale_as(p_cam->right, velocity, change);
        glm_vec3_sub(p_cam->pos, change, p_cam->pos);
    } else if (dir == UP){
        vec3 change;
        glm_vec3_scale_as((float*)WORLD_UP, velocity, change);
        glm_vec3_add(p_cam->pos, change, p_cam->pos);
    } else if (dir == DOWN){
        vec3 change;
        glm_vec3_scale_as((float*)WORLD_UP, velocity, change);
        glm_vec3_sub(p_cam->pos, change, p_cam->pos);
    }

}


void cam_processMouseMovement(Camera* p_cam, float xOff, float yOff, GLboolean constrainPitch){



    p_cam->yaw += xOff * p_cam->mouseSensitivity;
    p_cam->pitch += yOff * p_cam->mouseSensitivity;

    if (!constrainPitch){
        cam_updateCamVectors(p_cam);
        return;
    }

    if (p_cam->pitch > 89.0){
        p_cam->pitch = 89.0;
    } else if (p_cam->pitch < -89.0){
        p_cam->pitch = -89.0;
    }
    cam_updateCamVectors(p_cam);
}


void processMouseScroll(Camera* p_cam, float yoffset){
    p_cam->zoom -= yoffset;

    if (p_cam->zoom < 1.0){
        p_cam->zoom = 1.0;
    } else if (p_cam->zoom > 120.0){
        p_cam->zoom = 120.0;
    }
}


// static bool cam_updateCamVecNeeded(Camera* p_cam);




void cam_updateCamVectors(Camera* p_cam){
    // if (!cam_updateCamVecNeeded(p_cam)) return;

    vec3 nFront = {
        cosf(glm_rad(p_cam->yaw)) * cosf(glm_rad(p_cam->pitch)),
        sinf(glm_rad(p_cam->pitch)),
        sinf(glm_rad(p_cam->yaw)) * cosf(glm_rad(p_cam->pitch))
    };

    glm_vec3_normalize_to(nFront, p_cam->front);

    vec3 nRight;
    glm_vec3_cross(nFront,(float*)WORLD_UP, nRight);
    glm_vec3_normalize_to(nRight, p_cam->right);



    // glm_vec3_copy(p_cam->right, compRight);
    // glm_vec3_copy(p_cam->front, compFront);
}



// static bool cam_updateCamVecNeeded(Camera* p_cam){
//     return (p_cam->front == compFront &&
//             p_cam->right == compRight);
// }