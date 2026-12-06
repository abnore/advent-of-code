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
/*
 * BFS uses a Queue (First-In, First-Out) to keep track of which node to visit
 * next and a Visited set to avoid processing the same node twice or getting
 * stuck in cycles.
 *  1. Add the starting node to the queue and mark it as visited.
 *  2. Remove the front node from the queue.
 *  3. Find all unvisited neighbors of that node, mark them as visited, and add
 *     them to the back of the queue.
 *  4. Repeat steps 2 and 3 until the queue is empty.
*/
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

static int bfs(Light *lights, Light *start, int *d_one, int *d_two, int width)
{
    Light *queue[AMOUNT]={0};
    int q_count=0;
    queue_append(start, queue, &q_count);
    int level=0;

    int initial_value=q_count;
    while(level < width-1){
        initial_value--;

        Light *current = queue[0];
        queue_remove(queue, &q_count);

        for(int i=0; i<current->other_count; i++){
            Light *other = &lights[current->other[i]];
            if (!other->visited)
                queue_append(other, queue, &q_count);
        }
        if (initial_value == 0){
            level++;
            initial_value = q_count;
        }
    }

    for(int i=0; i<q_count; i++){
        int current_id = queue[i]->num;

        for(int j=0; j<q_count; j++){
            if(d_two[j] == current_id) return current_id;
        }
        d_one[i] = current_id;

    }
    return q_count;
}

int pt1(FILE* fp){
    Light lights[AMOUNT] = {0};
    int diag_one[AMOUNT] = {0};
    int diag_two[AMOUNT] = {0};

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
        // the first num in temp will connect to the rest, and all the others
        // need to connect the first one, but there are no implicit connections
        // to the group on the right hand side of -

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
    // line_arr[accum] = 1;

    int count=0;
    for(int i=0; i<AMOUNT; i++){
        if (lights[i].num){
            count++;
            int nextto=lights[i].other_count;
            // printf("%i:", lights[i].num);

            for(int j=0; j< nextto; j++){
                // printf(" %i ", lights[i].other[j]);
            }
            // printf("\n");
        }
    }

    int square = sqrt(count);
    // printf("there are %i unique numbers, that means this is a %ix%i square\n",
    //         count, square, square);

    int corner[4]; int corner_idx=0;
    for(int i=0; i<count; i++){
        if (lights[i].other_count == 2) {
            corner[corner_idx++] = i;
            // printf("Found a corner! It is light num %i connected with %i %i\n",
            //         lights[i].num, lights[i].other[0], lights[i].other[1]);
        }
    }

    // printf("I now have 4 corners, the first one being num %i\n"
    //         "Let us do a BFS on it\n", corner[0]);


    int diagonal_count = bfs(lights, &lights[corner[0]], diag_one, diag_two, square);

    Light *next_starting;

    // printf("The diagonal is: ");
    // for(int i=0; i<diagonal_count; i++){
    //     printf("%i ", diag_one[i]);
    // }
    // printf("\n");
    for(int i=0; i<diagonal_count; i++){
        if (lights[diag_one[i]].other_count == 2){
            // printf("Found a corner! %i\n", diag_one[i]);
            next_starting = &lights[diag_one[i]];
            break;
        }
    }

    for(int i=0; i<AMOUNT; i++){
        lights[i].visited = 0;
    }

    int num = bfs(lights, next_starting, diag_two, diag_one, square);

    return num;
}
