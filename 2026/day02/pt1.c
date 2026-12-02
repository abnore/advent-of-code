#include "main.h"

int pt1(FILE* fp){
    int answer=0;

    char waypoint[] = "roygbv";
    int ptr = 0;
    int len = 6; // index 0-5
    int c;
    char start = waypoint[ptr];
    while((c=fgetc(fp))!=EOF)
    {
        if (c=='\n') break;

        if(c==start) {
            answer += 6;
            // printf("%c\n", c);
        } else {
            int count=0;
            while(c!=start){
                start = waypoint[(++ptr)%len];
                count++;
            }
            answer += count;
        }
    }
    return answer;
}
