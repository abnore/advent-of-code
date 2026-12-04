#include "main.h"
#include <math.h>

int pt2(FILE* fp){
    int answer=0;

    char grid[50000];
    int count=0; // always a square, so we can take sqrt

    int c;
    while( (c=fgetc(fp)) != EOF){
        if (c == '\n') continue;
        grid[count++] = c;
    }
    int dim = sqrt(count); // rounding down so relax

    // No need checking most right col or bottom row
    for(int row=0; row<dim-1; row++){
        for(int col=0; col<dim-1; col++){
            int curr = row*dim + col;
            // Found a tree. Now we check every possible square from this
            if (grid[curr] != '#') continue;
            printf("Found # start - %i %i\n", col, row);

            // Now we are at a tree, and now we loop over the rest of the
            // row, for each row! Now we have to check everything, but we
            // do it with vectors! We find a tree, and calculate what the
            // vectors have to be for there to be a square, and we check!
            for (int dy = 0; row + dy < dim; dy++) {
                for (int dx = 1; col + dx < dim; dx++) {
                    int bx = col + dx;
                    int by = row + dy;

                    // find the next tree, this can be at any angle
                    if (grid[by * dim + bx] != '#') continue;

                    // the other corners are then variations of x and y that
                    // we already have
                    int dx_corner = col - dy;
                    int dy_corner = row + dx;
                    int cx = bx - dy;
                    int cy = by + dx;

                    // simple bounds check for the other vectors
                    if (dx_corner < 0 || cy >= dim) continue;

                    // And now we only need to check two positions
                    if (grid[dy_corner * dim + dx_corner] == '#' &&
                        grid[cy * dim + cx] == '#')
                    {
                        answer++;
                    }
                }
            }
        }
    }
    return answer;
}
