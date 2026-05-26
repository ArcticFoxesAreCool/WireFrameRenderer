

#include "initializingWindow.h"


extern Camera cam;
static float lastX = 0.5, lastY = 0.5;





void framebuffer_size_callback(__unused GLFWwindow* win, int width, int height){
    glViewport(0, 0, width, height);
}

void process_input(GLFWwindow* win){
    if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(win, true);
}


GLFWwindow* window_setup(int width, int height, const char* name, bool fullscreen){

    if (!glfwInit()) {
        fprintf(stderr, "couldn't load glfw");
        exit(1);
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWmonitor* mon = NULL;
    if (fullscreen){
        mon = glfwGetPrimaryMonitor();
    }
    

    GLFWwindow* p_win = glfwCreateWindow(width, height, name, mon, NULL);
    if (!(p_win)){
        printf("Window Creation Failed\n\n");
        glfwTerminate();
        exit(1);
    }
    glfwMakeContextCurrent(p_win);

    glfwSetInputMode(p_win, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(p_win, mouse_callback);
    

    glfwSetScrollCallback(p_win, scroll_callback);

    // glViewport(0, 0, width, height);
    glfwSetFramebufferSizeCallback(p_win, framebuffer_size_callback);

    return p_win;
}

static bool firstMouse = true;

void mouse_callback(__unused GLFWwindow* win, double xPos, double yPos){
    const float sensitivity = 0.1;

    if (firstMouse){
        firstMouse = false;
        lastX = xPos;
        lastY = yPos;
    }

    float xOffset = xPos - lastX;
    float yOffset = lastY - yPos;
    lastX = xPos;
    lastY = yPos;

    xOffset *= sensitivity;
    yOffset *= sensitivity;

    cam.yaw += xOffset;
    cam.pitch += yOffset;

    if (cam.pitch > 89.0){
        cam.pitch = 89.0;
    } else if (cam.pitch < -89.0){
        cam.pitch = -89.0;
    }
}


void scroll_callback(__unused GLFWwindow* win, __unused double xOff, double yOff){
    cam.zoom -= yOff;

    if (cam.zoom < 1.0){
        cam.zoom = 1.0;
    } else if (cam.zoom > 150.0){
        cam.zoom = 150.0;
    }
}




