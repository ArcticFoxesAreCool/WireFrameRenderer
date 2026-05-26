#ifndef MODEL_LOADING
#define MODEL_LOADING

#include <cglm/cglm.h>

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>


#define INITIAL_LINE_CAPACITY 8

typedef unsigned int uint;

typedef struct {
    uint indexA;
    uint indexB;
} Line;

typedef struct {
    vec3* points;
    Line* lines;

    uint num_points;
    uint num_lines;
} Shape;


void free_shape(Shape* p_shape);

void shape_from_file(Shape* p_shape, const char* filePath);



#endif