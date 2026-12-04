#include "main.h"
#include <math.h>

int pt1(FILE* fp){
    int answer=0;

    char grid[50000];
    int count=0; // always a square, so we can take sqrt

    int c;
    while( (c=fgetc(fp)) != EOF){
        if (c == '\n') continue;
        grid[count++] = c;
    }
    int dim = sqrt(count); // rounding down so relax

    // printf("Dim is %i\n", dim);

    // for(int i=0; i<dim*dim; i++){
    //     if (!(i % dim) && i) printf("\n");
    //     printf("%c",grid[i]);
    // }
    // printf("\n");

    // checking all squares, for each point
    printf("dim %i, count %i\n", dim, count);

    // No need checking most right col or bottom row
    for(int y=0; y<dim-1; y++){
        for(int x=0; x<dim-1; x++){
            int curr = y*dim + x;
            // Found a tree. Now we check every possible square from this
            if (grid[curr] != '#') continue;

            // Now we are at a tree
            for(int i=1; i<dim - x; i++)
            {
                // check square, spacing is always equal
                int next_x = curr + i;
                int next_y = curr + (i*dim);
                int next_xy = curr + (i*dim) + i;

                if ( grid[next_x]  /* first right*/ == '#' &&
                     grid[next_y]  /* down right */ == '#' &&
                     grid[next_xy] /* down left  */ == '#') {

                    // printf("Found a square(%i, %i, %i, %i)\n",
                    //         curr, next_x, next_y, next_xy);
                    answer++;
                }
                // printf("Found a tree (%i, %i)\n", y, x);
            }
        }
    }

    return answer;
}
