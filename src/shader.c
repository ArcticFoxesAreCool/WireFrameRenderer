// #define STB_IMAGE_IMPLEMENTATION
#include "shader.h"




char* shader_to_string(const char* path){
    FILE* phil = fopen(path, "r");
    if (!phil){printf("Failed to open file: %s\n", path);exit(1);}

    fseek(phil, 0, SEEK_END);
    uint str_len = ftell(phil) + 1 * sizeof(char);
    rewind(phil);

    char* string = malloc(str_len);
    if (!string) {printf("Malloc Failed\n");exit(1);}

    fread(string, sizeof(char), str_len, phil);

    fclose(phil);
    return string;
}


Shader make_shader(const char* vertex_path, const char* fragment_path){
    Shader vertex, fragment;
    int success;
    char errorInfo[512];


    vertex = glCreateShader(GL_VERTEX_SHADER);


    char* vertexCode = shader_to_string(vertex_path);
    glShaderSource(vertex, 1, (const GLchar *const *)&vertexCode, NULL);
    free(vertexCode);


    glCompileShader(vertex);


    glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
    if (!success){
        glGetShaderInfoLog(vertex, 512, NULL, errorInfo);
        printf("Compile Vertex Shader Failed\n%s\n\n", errorInfo);
        exit(1);
    }


    fragment = glCreateShader(GL_FRAGMENT_SHADER);

    char* fragmentCode = shader_to_string(fragment_path);
    glShaderSource(fragment, 1, (const GLchar *const *)&fragmentCode, NULL);
    free(fragmentCode);

    glCompileShader(fragment);

    glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
    if (!success){
        glGetShaderInfoLog(fragment, 512, NULL, errorInfo);
        printf("Compile Fragment Shader Failed\n%s\n\n", errorInfo);
        exit(1);
    }


    Shader id = glCreateProgram();
    glAttachShader(id, vertex);
    glAttachShader(id, fragment);
    glLinkProgram(id);

    glGetProgramiv(id, GL_LINK_STATUS, &success);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    if (!success){
        glGetProgramInfoLog(id, 512, NULL, errorInfo);
        printf("Linking Shaders Failed\n%s\n\n", errorInfo);
        exit(1);
    }

    
    return id;
}


void use_shader(Shader shade){
    glUseProgram(shade);
}


void setBool(Shader shade, const char* name, bool value){
    glUniform1i(glGetUniformLocation(shade, name), (int)value);
}
void setInt(Shader shade, const char* name, int value){
    glUniform1i(glGetUniformLocation(shade, name), value);
}
void setFloat(Shader shade, const char* name, float value){
    glUniform1f(glGetUniformLocation(shade, name), value);
}



void setDistanceScalingConstant(Shader shade, const Shape* p_shape, float diameter_scale, float model_scale){
    assert(p_shape && "shape in setDistScale Null");
    assert(p_shape->points && "points not found in setDistScale");

    vec3 minVec = {HUGE_VALF, HUGE_VALF, HUGE_VALF}, maxVec = {-HUGE_VALF, -HUGE_VALF, -HUGE_VALF};

    for(uint i = 0; i < p_shape->num_points; i++){
        glm_vec3_maxv(maxVec, p_shape->points[i], maxVec);
        glm_vec3_minv(minVec, p_shape->points[i], minVec);
    }
    
    glm_vec3_scale(minVec, model_scale, minVec);
    glm_vec3_scale(maxVec, model_scale, maxVec);


    float max_distance = glm_vec3_distance(minVec, maxVec);

   
    float scale = log2f(0.5) / (-max_distance * diameter_scale);

    setFloat(shade, "distance_scaling_constant", scale);
    printf("SCALE: %f\n", scale);
}