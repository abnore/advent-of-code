#include "main.h"

static char waypoint[] = "roygbv";
static int ptr = 0;
static int len = 6; // index 0-5

int pt1(FILE* fp){
    int answer=0;

    char c;
    char start = waypoint[ptr];
    while((c=(char)fgetc(fp))!=EOF)
    {
        if (c=='\n') break;

        if(c==start) {
            answer += 6;
            // printf("%c\n", c);
        } else {
            int count=0;
            while(c!=start){
                start = waypoint[(ptr++)%len];
                count++;
                if(c==start) answer += count;
            }
        }
    }
    return answer-1;
}
