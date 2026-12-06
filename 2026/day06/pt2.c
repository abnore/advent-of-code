#include "main.h"
#include <math.h>
#include <ctype.h>
#include <stdlib.h>

typedef struct Light{
    int num;
    int other[4]; // max 4, can be less
    int other_count;
    int x,y;
    int visited;
} Light;

#define AMOUNT 3000

static void queue_append(Light *l, Light **queue, int *len) {
    l->visited = 1;
    queue[*len] = l;
    (*len)++;
}
static void queue_remove(Light **queue, int *len) {
    for(int i=0; i<*len-1; i++){
        queue[i] = queue[i+1];
    }
    (*len)--;
}

static void bfs(Light *lights, Light *start, int try, int square, Light **next)
{
    Light *queue[AMOUNT]={0};
    int q_count=0;
    queue_append(start, queue, &q_count);

    int initial_value=q_count;
    int level=0;
    while(q_count){
        initial_value--;

        Light *current = queue[0];
        int c = current->num;

        if (next) {
            if (level == square-1 && current->other_count == 2)
                *next = current;
        }

        if (try==0)
            lights[current->num].x = level;
        else {
            int L1 = lights[current->num].x;
            int L2 = level;
            int x = (L1 + L2 - (square-1))/2;
            int y = L1 - x;
            lights[current->num].x = x;
            lights[current->num].y = y;
        }
        queue_remove(queue, &q_count);

        for(int i=0; i<current->other_count; i++){
            Light *other = &lights[current->other[i]];
            if (!other->visited) {
                queue_append(other, queue, &q_count);
            }
        }
        if (initial_value == 0){
            level++;
            initial_value = q_count;
        }
    }
}

int pt2(FILE* fp){
    Light lights[AMOUNT] = {0};
    int order[AMOUNT] = {0};

    char *line=NULL; size_t cap=0; ssize_t n; // getline
    int line_num=0, c; // for each line

    while( (n=getline(&line, &cap, fp))!= -1)
    {
        int accum=0; // build up the num
        int reading=0;
        int line_arr[5], line_count=0;// For creating connections

            while( (c=line[line_num++]) ) {
            int num;

            if (isdigit(c)){
                reading = 1;
                num = c-'0';
                accum *= 10;
                accum += num;
            } else reading = 0;

            if (!reading){
                line_arr[line_count++] = accum;
                accum=0;
            }
        }
        int first = line_arr[0];
        lights[first].num = first;

        for (int i = 1; i < line_count; i++) {
            int other = line_arr[i];
            lights[other].num = other;

            lights[first].other[lights[first].other_count++] = other;
            lights[other].other[lights[other].other_count++] = first;
        }
        line_num=0;
    }
    int count=0;
    for(int i=0; i<AMOUNT; i++){
        if (lights[i].num){
            count++;
        }
    }

    int square = sqrt(count);

    int corners[4]; int corner_idx=0;
    for(int i=0; i<count; i++){
        if (lights[i].other_count == 2) {
            corners[corner_idx++] = i;
        }
    }

    enum {FIRST, SECOND};
    Light *next_starting = NULL;
    bfs(lights, &lights[corners[0]],FIRST, square, &next_starting);
    for(int i=0; i<AMOUNT; i++){ lights[i].visited = 0; }
    bfs(lights, next_starting, SECOND, square, NULL);

    // for(int i=1; i<AMOUNT; i++){
    //     if(lights[i].num) printf("ID:%i (%i,%i)\n", lights[i].num, lights[i].x, lights[i].y);
    // }
    printf("ID:%i (%i,%i)\n", lights[1].num, lights[1].x, lights[1].y);
    printf("ID:%i (%i,%i)\n", lights[2].num, lights[2].x, lights[2].y);
    printf("ID:%i (%i,%i)\n", lights[3].num, lights[3].x, lights[3].y);
    printf("ID:%i (%i,%i)\n", lights[2026].num, lights[2026].x, lights[2026].y);

    // Simple vector calculation by hand, flip x and y and sign on x
    int v1x = lights[1].x - lights[2026].x;
    int v1y = lights[1].y - lights[2026].y;
    int new_v1x = 47;
    int new_v1y = 30;
    int new_2026x = new_v1x - v1y;
    int new_2026y = new_v1y + v1x;

    printf("New 2026 coords: (%i,%i)\n", new_2026x, new_2026y);
    return 0;
}
