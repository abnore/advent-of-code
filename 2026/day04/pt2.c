#include "main.h"
#include <stdlib.h>
#include <string.h>

int pt2(FILE* fp){

    char inst[] = "roygbv";
    int freq[6] = {0};

    int total_instructions = 0;
    char bigbuf[1<<15] = {0};
    int count=0;
    int c;
    while( (c=fgetc(fp)) != EOF  )
    {
        if (c == '\n') continue;
        bigbuf[count++] = (char)c;
        char *d = strchr(inst,c);
        if (d) {
            freq[d-inst]++;
        }
    }
    printf("\n --- Part 2: New approach ----\n");
    printf("The line is now %i long\n", count);

    // We have all the letters included, that means the last amount of instr is
    // 6, as we need at least one of each, we can remove this, but for sanity
    // i had to check
    // int total_uniq = 0;
    // for(int i = 0; i<6; i++){
    //     if (freq[i]) {
    //         // printf(" { %c : %i }\n", inst[i], freq[i]);
    //         total_uniq++;
    //     }
    // }

    int pattern_index=count;
    int match;
    int shortest=count;
    for(int i=0; i<count-6; i++){
        // printf("Turn: %i\n", i);
        for(int j=0; j<count; j++){
            char idx1 = bigbuf[j];
            char idx2 = bigbuf[j % pattern_index ];
            // printf("i:%i - %c vs i:%i - %c => ",
            //         j,(char)bigbuf[j], j%pattern_index, (char)bigbuf[j % pattern_index]);
            if ( idx1 == idx2 || idx1 == '?' || idx2 == '?') {
                // if they match all the way up its fine,
                // we do nothing, match=1
                match=1;
                // printf("Match on index %i\n", shortest);
            } else {
                // no match, break out, match=0
                match=0;
                // printf("NO Match on index %i\n", shortest);
                break;
            }
        }
        if (match){
            if (pattern_index < shortest) shortest = pattern_index;
        }
        pattern_index--;
    }


    return shortest;
}
