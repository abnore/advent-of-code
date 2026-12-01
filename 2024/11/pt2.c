#include "main.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    uint64_t num;
    int freq_count;
    int descendents;
} Stone;

// cache for memoization, and we will make this huge
#define CACHE_SIZE 1024*1024
static Stone cache[CACHE_SIZE]={0};
static int cache_count=0;

static void cache_stone(uint64_t stone){
    cache[cache_count++] = (Stone){
        .num = stone,
        .freq_count = 1,
        .descendents = 0
    };
}
static Stone *cache_lookup(uint64_t stone){
    for(int i=0; i<cache_count; i++){
        if (cache[i].num == stone){
            return &cache[i];
        }
    }
    return NULL;
}

static int count_digits(uint64_t num){
    int amount=0;
    while(num){
        num /= 10;
        amount++;
    }
    return amount;
}
// function to split a number in two. checking is outside
static void split(uint64_t *left, uint64_t *right, uint64_t stone, int digits)
{
    int num = digits/2;
    int value=1;
    while(num--) value*=10;
    *left = stone / value;
    *right = stone % value;
}



// split a num down until it cant split anymore, count how many descendant it
// needs, cache it, increase freq_count on it.
// Finally, count descendant * frequency
static int evolve_stone(uint64_t *stones_arr, int *s_count,
        uint64_t stone, int remaining)
{
    if (remaining == 0) return 1;
    remaining--;
    Stone *s = cache_lookup(stone);
    int digits = count_digits(stone);

    if (s){
        s->freq_count++;
        return 0;
    }

    int descendents=0;

    if (stone == 0) {
        stones_arr[(*s_count)++] = 1;
        descendents += evolve_stone(stones_arr, s_count, 1, remaining);
    } else if (digits % 2) {
        // stones_arr[(*s_count)++] = stone * 2024;
        descendents += evolve_stone(stones_arr, s_count, stone * 2024, remaining);
    } else {
        // if we have it cached, we increase freq and move on
        // if we have reached the bottom we return 1 for counting
        // if we are here, we need to recursivly move down by calling split on it
        // with -2 and -1 of s_count being the new stones
        uint64_t left,right;
        split(&left,&right, stone, digits);
        descendents += evolve_stone(stones_arr, s_count, left, remaining);
        descendents += evolve_stone(stones_arr, s_count, right, remaining);
    }


    cache_stone(stone);
    return descendents;
}

int pt2(FILE* fp){
    // read in line, removing new-line
    char *start=NULL; size_t cap=0;
    ssize_t n = getline(&start, &cap, fp); start[n-1]=0;

    printf("Initial line is <%s>\n", start);

    uint64_t stones[BUFSIZ]={0};
    uint64_t stones_new[BUFSIZ]={0};
    int s_count=0;
    int snew_idx=0;

    // process line
    int s_ptr=0;
    for(int i=0; i<n; i++)
    {
        // search up to space
        while(start[i] != ' ' && i+1 < n) i++;

        stones[s_count++] = atol(&start[s_ptr]);
        s_ptr = i+1;
    }


    int ROUNDS = 6;
    for(int i=0; i<ROUNDS; i++){

        for(int j=0; j<s_count; j++){
            int d = evolve_stone(stones_new, &snew_idx, stones[j], ROUNDS - i);
            Stone *s = cache_lookup(stones[j]);
            if(s) s->descendents += d;
        }
        memcpy(stones, stones_new, snew_idx * sizeof(uint64_t));
        memset(stones_new, 0, snew_idx* sizeof(uint64_t));
        s_count = snew_idx;
        snew_idx = 0;

        for(int j=0; j<s_count; j++){
            printf("%llu ", stones[j]);
        }
        printf("\n");

    }

    printf("cached: ");
    uint64_t tally = 0;
    for(int i=0; i<cache_count; i++){
        tally += cache[i].freq_count * cache[i].descendents * 6;
        printf("%llu - freq %i desc %i\n", cache[i].num, cache[i].freq_count, cache[i].descendents);
    }
    printf("tally = %llu, while s_count = %i \n", tally,s_count);

    return 1;
}
