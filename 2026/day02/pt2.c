#include "main.h"

#if 0
static int freq[6] = {0};

int pt2(FILE* fp){
    char c;
    while((c=(char)fgetc(fp))!=EOF)
    {
        switch(c){
            case 'r': freq[0]+=1;break;
            case 'o': freq[1]+=1;break;
            case 'y': freq[2]+=1;break;
            case 'b': freq[3]+=1;break;
            case 'g': freq[4]+=1;break;
            case 'v': freq[5]+=1;break;
            default: break;
        }
    }
    int answer=0;
    // accounting for missing letters. Every letter, besides last, has one jump
    // to 5, there (n) times - 1. so we can count amounts of letters, and take
    // it away
    int amount_input = 6;
    for(int i=0; i<6; i++){
        if (freq[i]){
            answer += freq[i]*6;
        }  else {
            amount_input--;
        }
        printf("%i ", freq[i]);
    }
    printf("\n");

    return answer-amount_input;
}

#else
/* Alternative solution, as i got the correct result, but a little lucky. There
 * are bugs in the code, and I am trying for a more robust solution, reusing
 * some logic from part 1.
 * */
#include "main.h"

int pt2(FILE* fp){
    int answer=0;

    char waypoint[] = "roygbv";

    int freq[6] = {0};
    int remaining=0;
    int ptr = 0;
    int len = 6;
    int c;
    char start = waypoint[ptr];
    while((c=fgetc(fp))!=EOF && c != '\n')
    {
        switch(c){
            case 'r': freq[0]+=1;break;
            case 'o': freq[1]+=1;break;
            case 'y': freq[2]+=1;break;
            case 'g': freq[3]+=1;break;
            case 'b': freq[4]+=1;break;
            case 'v': freq[5]+=1;break;
            default: break;
        }
        remaining++;
    }

    // For each instructions consumed, traverse once
    while (remaining)
    {
        int distance = 6; // default distance to itself, if not moved

        // Find the correct bin and record distance to that place, then 6 for
        // each that is the same
        while (!freq[ptr]){
            ptr = (ptr + len - 1) % len;
            distance--;
        }

        // Take from the bins, until no more remaining
        freq[ptr]--;
        remaining--;

        answer += distance;
    }
    return answer;
}
#endif
