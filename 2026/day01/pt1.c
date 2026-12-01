#include "main.h"
#include <stdlib.h>

typedef struct {
    int ids[BUFSIZ];
    int freq[BUFSIZ];
    int count;
    int high[3];
} ID;

static int contains(ID *ids, int num) {
    for(int i=0; i<ids->count; i++)
        if (ids->ids[i] == num){ ids->freq[i]++; return 1; }
    return 0;
}

int pt1(FILE* fp){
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

    /* Slight cheating but I pipe the output to grep -E and do a regex search
     * for the 3 highest, which turned out to be 6 and 7. Multiplying in the
     * shell gave me the answer. */
    // for(int i=0; i<all_ids.count; i++)
    // {
    //     printf("ID: %i, freq: %i\n", all_ids.ids[i], all_ids.freq[i]);
    // }


    /* --- For the sake of programaticly solving it --- */

    /* Take out the three highest frequencies, and store the indecies */
    int hi=0; int mi=0; int lo=0;
    int hi_idx=0; int mi_idx=0; int lo_idx=0;

    for(int i=0; i<all_ids.count; i++){
        int cur = all_ids.freq[i];

        // Check each number, and bubble up, storing indecies
        if (cur >= lo) {
            lo = cur;   lo_idx = i;
        }

        if (lo > mi) {
            lo = mi;    lo_idx = mi_idx;
            mi = cur;   mi_idx = i;
        }
        if (mi > hi){
            mi = hi;    mi_idx = hi_idx;
            lo = mi;    lo_idx = mi_idx;
            hi = cur;   hi_idx = i;
        }

        all_ids.high[0] = hi_idx;
        all_ids.high[1] = mi_idx;
        all_ids.high[2] = lo_idx;
        // printf(" current: %i => %i %i %i\n", cur, hi, mi, lo);
    }

    for(int i=0; i<3; i++){
        answer *= all_ids.ids[all_ids.high[i]];
        printf(" idx:%i => freq: %i - id: %i\n",
                all_ids.high[i],
                all_ids.freq[all_ids.high[i]],
                all_ids.ids[all_ids.high[i]]);

    }

    return answer;
}
