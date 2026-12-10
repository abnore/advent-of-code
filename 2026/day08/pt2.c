#include "main.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Inverse of the triangl number, using the quadratic formula, ignoring negative
// numbers
static int inv_triangle(uint64_t n){
    return (sqrt(1+(8*n))-1)/2;
}

static uint64_t triangle(int n){
    return ((uint64_t)n*((uint64_t)n+1))/2;
}

// Ok we need to make a level reverse itself..
static int index_from_level(uint64_t index, int level, int seed_len){
    int level_start = seed_len + triangle(level-1);
    // this should reverse it
    int local_idx = index - level_start;
    return 2*level - 2 - local_idx;
}

int pt2(void)
{
    char *seed = "gsvckrtf";
    uint64_t start = 1476;
    int length = 16;
    // char *seed = "abcde";
    // uint64_t start = 60;
    // int length = 8;
    int seed_len = strlen(seed);

    start += 100000000000000;
    // Naive algorithm doesnt work for part 2.... Here we need to see a pattern
    // int N=1, target=5;

    // printf("N levels we need is %i\n", inv_triangle(start+length));
    // printf("The triangle numbers starts at %llu\n", triangle(14142135));
    // printf("The next triangle number is %llu\n", triangle(14142136));

    // printf("This means this level is %llu letters + seed length long\n",
    //         triangle(14142136)-triangle(14142135));

    // printf("N levels we need is %i\n", inv_triangle(start+length));
    // printf("N levels we need is %i\n", inv_triangle(14142135));
    // printf("N levels we need is %i\n", inv_triangle(5317));
    // printf("N levels we need is %i\n", inv_triangle(102));
    // printf("N levels we need is %i\n", inv_triangle(13));
    // printf("Total amount for %i is %llu\n", 5, triangle(5));

    // int test = inv_triangle(18);
    // int test2 = triangle(5);
    // printf(" %i %i\n", test, test2);

    // Okey when i know levels, i know length of that section!
    //
    // level 5 contains 5 letters, it starts at the triangle number for 5 (15)
    // and its array is rev from where it came. So for each letter we need to
    // move back and find its origin. We need a local index, and a index from
    // level.
    for(int i=0; i<length; i++) {
        uint64_t index = start - 1 + i;

        //If still outside of seed, try again
        while(index >= seed_len)
        {
            int level = inv_triangle(index - seed_len) + 1;
            index = index_from_level(index, level, seed_len);
        }

        printf("%c",seed[index]);
    }

    printf("\n");
    return 0;
}
