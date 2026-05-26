#version 330 core
layout (location = 0) in vec3 pos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform vec3 cam_pos;

out float dist;

void main(){
    gl_Position = projection * view * model * vec4(pos, 1.0);

    dist = distance(cam_pos, (model * vec4(pos, 1.0)).xyz);
}