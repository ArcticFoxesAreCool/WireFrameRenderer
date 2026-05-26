#include "camera.h"
#include "shader.h"
#include "modelLoading.h"

#include "initializingWindow.h"


Camera cam;


void moving(GLFWwindow* win, Camera* p_cam);


float dt = 0.006;
float lastFrame;







int main(int argc, char** argv){
    
    Shape cube;
    // shape_from_file(&cube, "./models/Square Pyramid.obj");
    // shape_from_file(&cube, "./models/Monkey.obj");
    // shape_from_file(&cube, "./models/deer.obj");
    // shape_from_file(&cube, "./models/cat.obj");
    // shape_from_file(&cube, "./models/CROCODIL.OBJ");
    // shape_from_file(&cube, "./models/Duck.obj");
    // shape_from_file(&cube, "./models/Cube.obj");
    shape_from_file(&cube, argv[1]);
    


    
    const double viewRange = 400.0;
    // cam.movementSpeed = SPEED * 00;

    const bool willScale = true;
    const float scale = 0.01 * 100;

    const bool willRot = false;
    const vec3 rot = {-1, 0, 0};

   
    cam_initCam(&cam, (vec3){0, 0, 5}, (vec3){0, 0, 0}, (float*)WORLD_UP);


    
    // 2560 × 1600
    int win_width = 2560, win_height = 1600;
    // int win_width = 1280, win_height = 800;
    GLFWwindow* win = window_setup(win_width, win_height, "Wire Frame Renderer", true);
    glfwGetWindowSize(win, &win_width, &win_height);


    lastFrame = glfwGetTime();



    uint VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    
    uint VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vec3) * cube.num_points, (float*)cube.points, GL_STATIC_DRAW);

    // glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    



    uint EBO;
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, cube.num_lines * sizeof(Line), (uint*)cube.lines, GL_STATIC_DRAW);
    // glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indes), indes, GL_STATIC_DRAW);



    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, (void*)0);
    glEnableVertexAttribArray(0);

    
    Shader shader_program = make_shader("./src/vertexShader.glsl", "./src/fragmentShader.glsl");
    use_shader(shader_program);


    
   
    mat4 model = GLM_MAT4_IDENTITY_INIT;
    if (willRot) glm_rotate(model, glm_rad(90.0), (float*)rot);
    if (willScale) glm_mat4_scale(model, scale);
    model[3][3] = 1.0;

    uint modelLoc = glGetUniformLocation(shader_program, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, (float*)model);


    mat4 view = GLM_MAT4_IDENTITY_INIT;
    cam_getViewMatrix(&cam, view);
    // glm_mat4_scale(view, scale);

    uint viewLoc = glGetUniformLocation(shader_program, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, (float*)view);

    

    mat4 projection = GLM_MAT4_IDENTITY_INIT;
    glm_perspective(glm_rad(cam.zoom), (float)win_width / (float)win_height, 0.1, viewRange, projection);
    // glm_mat4_scale(projection, scale);

    uint projectionLoc = glGetUniformLocation(shader_program, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, (float*)projection);


    uint camPosLoc = glGetUniformLocation(shader_program, "cam_pos");
    glUniform3fv(camPosLoc, 1, (float*)cam.pos);

    // uint frameCount = 0, second = 1;


    // setFloat(shader_program, "distance_scaling_constant", 0.25);
    if (willScale)
        setDistanceScalingConstant(shader_program, &cube, 0.75, scale);
    else
        setDistanceScalingConstant(shader_program, &cube, 0.75, 1.0);



    while(!glfwWindowShouldClose(win)){
        process_input(win);

        dt = glfwGetTime() - lastFrame;
        lastFrame = glfwGetTime();

        // frameCount++;
        // if (lastFrame > second){
            // printf("FPS: %.2f\n", 1 / dt);
            // second++;
            // frameCount = 0;
        // }

        // printf("ms per frame: %f\n", dt * 1000);

        // glClearColor(0.039, 0.2, 0.035, 1.0);
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);



        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBindVertexArray(VAO);



        glUseProgram(shader_program);

        
        glUniform3fv(camPosLoc, 1, (float*)cam.pos);


        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, (float*)model);

        cam_getViewMatrix(&cam, view);
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, (float*)view);

        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, (float*)projection);

        
        glDrawElements(GL_LINES, cube.num_lines * 2, GL_UNSIGNED_INT, 0);
        
        

        moving(win, &cam);
        
        
        cam_updateCamVectors(&cam);


        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    free_shape(&cube);

    glfwTerminate();
}




void moving(GLFWwindow* win, Camera* p_cam){
    if (glfwGetKey(win, GLFW_KEY_W)){
        cam_processKeyboard(p_cam, FORWARD, dt);
    }
    if (glfwGetKey(win, GLFW_KEY_S)){
        cam_processKeyboard(p_cam, BACKWARD, dt);
    }
    if (glfwGetKey(win, GLFW_KEY_A)){
        cam_processKeyboard(p_cam, LEFT, dt);
    }

    if (glfwGetKey(win, GLFW_KEY_D)){
        cam_processKeyboard(p_cam, RIGHT, dt);
    }
    if (glfwGetKey(win, GLFW_KEY_SPACE)){
        cam_processKeyboard(p_cam, UP, dt);
    }
    if (glfwGetKey(win, GLFW_KEY_LEFT_SHIFT)){
        cam_processKeyboard(p_cam, DOWN, dt);
    }
}