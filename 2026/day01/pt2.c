#include "main.h"
#include <stdlib.h>

typedef struct {
    int ids[BUFSIZ];
    int freq[BUFSIZ];
    int count;
    int lowest[3];
} ID;

static int contains(ID *ids, int num) {
    for(int i=0; i<ids->count; i++)
        if (ids->ids[i] == num){ ids->freq[i]++; return 1; }
    return 0;
}

int pt2(FILE* fp){
    int answer=1;

    ID all_ids={0};

    char *line = NULL;
    size_t cap=0;
    ssize_t n;
    while( (n=getline(&line, &cap, fp) != -1) ){
        int num = atoi(line);

        if (!contains(&all_ids, num))  {
            all_ids.ids[all_ids.count] = num;
            all_ids.freq[all_ids.count++] = 1;
        }
    }

    /* --- pt2 want the lowest. flip the sorting --- */

    /* Take out the three lowest frequencies, and store the indecies */
    int hi=9999; int mi=9999; int lo=9999;
    int hi_idx=0; int mi_idx=0; int lo_idx=0;

    for(int i=0; i<all_ids.count; i++){
        int cur = all_ids.freq[i];

        // Check each number, and bubble down, storing indecies
        // ..... hi mi lo
        if (cur <= hi) {
            hi = cur;  hi_idx = i;
        }

        if (hi < mi) {
            hi = mi;   hi_idx = mi_idx;
            mi = cur; mi_idx = i;
        }
        if (mi < lo){
            mi = lo;   mi_idx = lo_idx;
            hi = mi;   hi_idx = mi_idx;
            lo = cur;  lo_idx = i;
        }

        all_ids.lowest[0] = hi_idx;
        all_ids.lowest[1] = mi_idx;
        all_ids.lowest[2] = lo_idx;
        // printf(" current: %i => %i %i %i\n", cur, hi, mi, lo);
    }

    for(int i=0; i<3; i++){
        answer *= all_ids.ids[all_ids.lowest[i]];
        printf(" idx:%i => freq: %i - id: %i\n",
                all_ids.lowest[i],
                all_ids.freq[all_ids.lowest[i]],
                all_ids.ids[all_ids.lowest[i]]);
    }

    return answer;
}
