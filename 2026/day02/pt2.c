#include "main.h"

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
