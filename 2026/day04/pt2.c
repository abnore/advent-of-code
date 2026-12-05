#include "main.h"
#include <stdlib.h>
#include <string.h>

static int str_match(char *str1, char *str2, int len){
    int res=0; int idx=0;
    while(len--){
        char one = str1[idx];
        char two = str2[idx];
        idx++;
        if ( one == '?' || two == '?') continue;
        if (one != two) return 0;
    }
    return 1;
}


int pt2(FILE* fp){

    char inst[] = "roygbv";

    int total_instructions = 0;
    int bigbuf[50000] = {0};
    int c;
    while( (c=fgetc(fp)) != EOF  )
    {
        break;
    }
    return total_instructions;
}
