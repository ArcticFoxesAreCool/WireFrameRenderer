#include "modelLoading.h"

#include "shader.h"


static void handle_f(Shape* p_shape, uint* p_line_capacity, const char* ln);
static void appendLine(Shape* p_shape, uint* p_line_capacity, Line line);



void free_shape(Shape* p_shape){
    free(p_shape->points);
    p_shape->points = NULL;
    free(p_shape->lines);
    p_shape->lines = NULL;

    p_shape->num_lines = 0;
    p_shape->num_points  = 0;
}

void shape_from_file(Shape* p_shape, const char* filePath){
    p_shape->points = NULL;
    p_shape->lines = NULL;
    p_shape->num_lines = 0;
    p_shape->num_points  = 0;

    
    char* philJr = shader_to_string(filePath);
    
    char* newPhil = strstr(philJr, "v ");
    char* vertTime = newPhil;


    uint counter = 0;

    while (newPhil){

        counter++;
        // printf("Number of points: %u\n\n", counter);
     

        newPhil = strstr(newPhil, "v ");
        if (newPhil) newPhil++;
    }

    if (counter) counter--; 
    p_shape->num_points = counter;
    // printf("verticies: %u", counter);

    p_shape->points = malloc(sizeof(vec3) * counter);
    if (!p_shape->points){
        printf("Malloc Failed");
        exit(1);
    }

    
    for(uint i = 0; i < counter; i++){
        sscanf(vertTime, "v %f %f %f\n", &p_shape->points[i][0], &p_shape->points[i][1], &p_shape->points[i][2]);
        // printf("%d  %.2f\n", i, p_shape->points[i][0]);

        vertTime++;
        vertTime = strstr(vertTime, "v ");
    }

    uint line_capacity = INITIAL_LINE_CAPACITY;
    p_shape->lines = malloc(sizeof(Line) * INITIAL_LINE_CAPACITY);
    if (!p_shape->lines){
        printf("Malloc Failed\n");
        exit(1);
    }

    char* lnTime = strstr(philJr, "f ");




    while (lnTime){
        // printf("A");
        // fflush(stdout);

        handle_f(p_shape, &line_capacity, lnTime + 2);
        lnTime++;
        lnTime = strstr(lnTime, "f ");
    }



    // printf("capacity %u\n", line_capacity);

    free(philJr);
}

char* my_strnchr(const char* str, char ch, size_t n);


// ln refers to index of first number, not f
static void handle_f(Shape* p_shape, uint* p_line_capacity, const char* ln){
    char* nums = (char*)ln;
    Line temp;
    // printf("\n");
    if (  my_strnchr(nums, '/', (size_t)(strchr(nums, ' ') - nums))  ){
        // printf("SLASHES\n");

        while (strchr(nums, '\n') > strchr(nums, ' ') && strchr(nums, ' ') && (int)(strchr(nums, '\n') - strchr(nums, ' ')) != 1){
            sscanf(nums, "%d/", &temp.indexA);
            nums = strchr(nums, ' ') + sizeof(char);
            sscanf(nums, "%d/", &temp.indexB);

            // printf("(%d, %d)\n", temp.indexA, temp.indexB);
            temp.indexA--;
            temp.indexB--;
            // if (temp.indexA == temp.indexB + 1){
                // printf("nums: (%.5s)\n", nums);
                // exit(1);
            // }

            appendLine(p_shape, p_line_capacity, temp);
        }
    } else {

        while (strchr(nums, '\n') > strchr(nums, ' ') && strchr(nums, ' ')){
            sscanf(nums, "%d %d", &temp.indexA, &temp.indexB);
            temp.indexA--;
            temp.indexB--;
            appendLine(p_shape, p_line_capacity, temp);

            nums = strchr(nums, ' ') + sizeof(char);

        }
    }
    sscanf(ln, "%d", &temp.indexA);
    sscanf(nums, "%d", &temp.indexB);
    // printf("(%d, %d)\n", temp.indexA, temp.indexB);

    temp.indexA--;
    temp.indexB--;
    appendLine(p_shape, p_line_capacity, temp);
    
}

static void appendLine(Shape* p_shape, uint* p_line_capacity, Line line){
    for(uint i = 0; i < p_shape->num_lines; i++)
        if ( (p_shape->lines[i].indexA == line.indexA && p_shape->lines[i].indexB == line.indexB) ||
             (p_shape->lines[i].indexA == line.indexB && p_shape->lines[i].indexB == line.indexA) )
            return;

 
    if (p_shape->num_lines == *p_line_capacity){
        (*p_line_capacity) *= 2;
        p_shape->lines = realloc(p_shape->lines, *p_line_capacity * sizeof(Line));
        if (!p_shape->lines){
            printf("Realloc Failed\n");
            exit(1);
        }
    
    }
    p_shape->lines[p_shape->num_lines] = line;
    p_shape->num_lines++;
}




char* my_strnchr(const char* str, char ch, size_t n){
    for (size_t i = 0; i < n; i++){
        if (str[i] == ch){
            return (char*)(str + i);
        }
    }
    return NULL;
}