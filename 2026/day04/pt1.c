#include "main.h"
#include <stdlib.h>
#include <string.h>

static char *compress_string(char *barcode, int len){
    char *comp = malloc(sizeof(char)*len+1);
    memset(comp, 0, sizeof(char)*len+1);
    int idx_comp=0;
    int idx_barcode=0;
    while(barcode[idx_barcode] == '?') idx_barcode++; // skip leading '?'

    // first letter
    while(idx_barcode < len){
        if (barcode[idx_barcode] == '?') {
            // find out if any letters left, if not, we are done
            int trailing=idx_barcode;
            int cut = 1;
            while(trailing < len) {
                if(barcode[trailing++] == '?'){
                    continue;  // check the next one
                } else {
                    cut = 0; // there is a normal letter
                }
            }
            if (cut) return comp;
        }
        comp[idx_comp++] = barcode[idx_barcode++];
    }
    return comp;
}

static char *uniq_color_count(char *line, char *ref, int len)
{
    int freq[64] = {0};

    for(int i=0; i<len; i++){
        char c = line[i];
        char *d = strchr(ref,c);
        if (d) {
            freq[d-ref]++;
        }
    }
    int min_len=0;
    char *alt_string = malloc(sizeof(char)*len + 1);
    for(int i=0; i<6; i++){
        if(freq[i]) {
            alt_string[min_len++] = ref[i];
        }
    }
    alt_string[min_len] = '\0';
    return alt_string;
}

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

static int permutations(char *unique, char *compstr, int maxlen,
        int target_len,int unique_len, int rec_idx, char *build)
{
    int length=0;

    // Build the permutations with recursive, first when do we breakout of it
    // -- Base case --
    if (rec_idx == target_len){
        // printf("build %.*s\n",target_len, build);
        // repeat the pattern to fill up the build string
        for(int i=0; i<maxlen-target_len; i++){
            build[target_len+i] = build[i%target_len];
        }
        if(str_match(compstr, build, maxlen)) {
            // printf("Found a match, returning %.*s\n",target_len, build);
            return rec_idx;
        }
        // If no match but we are still done
        return 0;
    }

    // For each letter of the unique string, build up pattern
    for (int i=0; i<unique_len; i++){
        build[rec_idx] = unique[i];
        length = permutations(unique, compstr, maxlen, target_len,
                                unique_len, rec_idx + 1, build);
        if (length) break;
    }
    // nothing has happened, no match no nothing!!
    return length;
}

int pt1(FILE* fp){

    char inst[] = "roygbv";

    int total_instructions = 0;
    char *barcode=NULL;
    size_t cap=0;
    ssize_t n;

    while( (n=getline(&barcode, &cap, fp)) != -1 )
    {
        barcode[--n]='\0'; // remove \n
        // printf("Barcode <%s> len=%zu\n", barcode, n);

        // Removing trailing and leading wildcards, and now we dont need the
        // original line anymore. We have a maximum length of the pattern now
        char *compressed = compress_string(barcode, n);
        int max_len = strlen(compressed);
        // printf("Compressed line: <%s> len=%i\n", compressed, max_len);

        // Here we know its 1, count it and skip
        if (max_len <= 1) {
            total_instructions += 1;
            continue;
        }

        // Count up the minimum unique colors and create the reference for
        // searching. Alss
        char *minimum_search = uniq_color_count(compressed,inst,max_len);
        int min_len=strlen(minimum_search);
        if (!min_len) min_len = 1;

        // printf("Unique colors <%s>, len=%i\n", minimum_search, min_len);
        // printf("\n");

        if (max_len == min_len) {
            total_instructions += min_len;
            continue;
        }

        char *build = malloc(sizeof(char) * max_len + 1);
        memset(build, 0, max_len+1);

        for(int i=min_len; i<=max_len; i++){
            int length = permutations(minimum_search, compressed,
                                    max_len, i, min_len, 0, build);
            if (length) {
                total_instructions += length;
                break;
            }
        }

        free(build);
        free(compressed);
        free(minimum_search);
    }

    // printf("Do we match? %s\n", str_match("bg?v", "bgbv", 4) ? "yes" : "no");

    free(barcode);
    return total_instructions;
}
