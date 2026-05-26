#version 330 core

uniform float distance_scaling_constant;

out vec4 FragColor;

in float dist;

void main(){
    vec4 farColor = vec4(1.0, 1.0, 1.0, 1.0);
    // vec4 closeColor = vec4(0.0, 0.6, 1.0, 1.0);
    vec4 closeColor = vec4(1.0, 1.0, 1.0, 1.0);

    // farColor = vec4(1, 1, 1, 1); closeColor = vec4(1, 1, 1, 1);

    FragColor = mix(farColor, closeColor, exp2(-dist * distance_scaling_constant));
    // FragColor = mix(farColor, closeColor, 0.5);
}