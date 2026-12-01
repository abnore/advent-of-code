#include "main.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    uint64_t num;
    int remaining;
    uint64_t descendents;
} Stone;

// cache for memoization, and we will make this huge
#define CACHE_SIZE 1024*1024
static Stone cache[CACHE_SIZE]={0};
static int cache_count=0;

static void cache_stone(uint64_t stone, int remaining, uint64_t descendents){
    cache[cache_count++] = (Stone){
        .num = stone,
        .remaining = remaining,
        .descendents = descendents
    };
}

static Stone *cache_lookup(uint64_t stone, int remaining){
    for(int i=0; i<cache_count; i++){
        if (cache[i].num == stone && cache[i].remaining == remaining){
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


/* Every stone needed a full evolution, memoize the results in the large cache
 * and use the lookup to break early if we have seen it play out before
 * Also no need to store in the array anymore, we only count descendents, we
 * dont really care what the look like
 *
 * Tallying each stone, letting it play out is all we needed. I removed the
 * caches, and storing in the array. Only one recursive kick-off for each
 * original number
 * */
static uint64_t evolve_stone(uint64_t stone, int remaining)
{
    if (remaining == 0)
        return 1;

    Stone *s = cache_lookup(stone, remaining);
    if (s)
        return s->descendents;

    uint64_t descendents = 0;
    int digits = count_digits(stone);

    if (stone == 0) {
        descendents = evolve_stone(1, remaining - 1);

    } else if (digits % 2) {
        descendents = evolve_stone(stone * 2024, remaining - 1);

    } else {
        uint64_t left, right;
        split(&left, &right, stone, digits);

        descendents += evolve_stone(left, remaining - 1);
        descendents += evolve_stone(right, remaining - 1);
    }

    cache_stone(stone, remaining, descendents);

    return descendents;
}

uint64_t pt2(FILE* fp){
    // read in line, removing new-line
    char *start=NULL; size_t cap=0;
    ssize_t n = getline(&start, &cap, fp); start[n-1]=0;

    printf("Initial line is <%s>\n", start);

    uint64_t stones[BUFSIZ]={0};
    int s_count=0;

    // process line
    int s_ptr=0;
    for(int i=0; i<n; i++)
    {
        // search up to space
        while(start[i] != ' ' && i+1 < n) i++;

        stones[s_count++] = atol(&start[s_ptr]);
        s_ptr = i+1;
    }


    int ROUNDS = 75;
    uint64_t tally = 0;
    for(int j=0; j<s_count; j++){
        tally += evolve_stone(stones[j], ROUNDS);
    }

    return tally;
}
