#include "main.h"
#include "hash.h"
#include <regex.h>
#include <string.h>
#include <stdlib.h>

// There are multiple lines on the same key. I need a linked list of multiple
// keys. Simplest thing i could think of... We need to express distance though
typedef struct Location {
    int x, y, z;
    Vec2 pos;
    char *ref1;
    char *ref2;
    struct Location *next;
} Location;

int pt2(FILE* fp)
{
    //To match on the 3 cases the location can be described as!
    //This is a gnarly RegEx and I am damn proud of it!!
    const char* pattern = "^([A-Z]+)[ ]is[ ]"                     // name
                          "(at|[+-][0-9]+,[+-][0-9]+|between)[ ]" // loc type
                          "([0-9]+,[0-9]+|"                       // absolute
                          "from[ ]([A-Z]+)|"                      // relative
                          "([A-Z]+)[ ]and[ ]([A-Z]+))$";          // between
    regex_t preg;
    size_t nmatch=10;
    regmatch_t pmatch[nmatch];
    int ret = regcomp(&preg, pattern, REG_EXTENDED | REG_NEWLINE);

    char *line=NULL;
    size_t cap=0;
    ssize_t n;

    hashmap hm = {0};

    // Read in every line and store it
    while ((n = getline(&line, &cap, fp)) != -1)
    {
        if (regexec(&preg, line, nmatch, pmatch, 0) != 0) continue;

        Location *loc = calloc(1, sizeof(*loc));
        char *name = capture(line, pmatch[1]);

        if (pmatch[4].rm_so != -1) {
            loc->x = 1;
            loc->y = 1;
            loc->ref1 = capture(line, pmatch[4]);
            sscanf(line + pmatch[2].rm_so, "%d,%d", &loc->pos.x, &loc->pos.y);

        } else if (pmatch[5].rm_so != -1) {
            loc->x = 2;
            loc->y = 1;
            loc->z = 1;
            loc->ref1 = capture(line, pmatch[5]);
            loc->ref2 = capture(line, pmatch[6]);

        } else {
            loc->x = 1;
            sscanf(line + pmatch[3].rm_so, "%d,%d", &loc->pos.x, &loc->pos.y);
        }

        // try getting the key, if it exists we store in the next, and replace
        // it, otherwise we only store a null
        loc->next = (Location *)hm_get(&hm, name);
        hm_put(&hm, name, (uintptr_t)loc);
        free(name);
    }
    // Create mirrors of all relationship, not absolute. Luckily i already have
    // the functionality for this through my library, hashmap. I will iterate
    // through all keys
    hashmap mirror = {0};
    hm_it it = hm_iterator(&hm);

    while (hm_it_next(&it)) {
        Location *loc = (Location*)it.value;

        // 2A = B + C
        // B = 2A - C - ref1
        // C = 2A - B - ref2
        while (loc) {
            // Mirror for ref1
            if (loc->y != 0) {
                Location *m = calloc(1, sizeof(*m));

                m->x = loc->y;
                m->y = loc->x;
                m->z = -loc->z;

                m->pos.x = -loc->pos.x;
                m->pos.y = -loc->pos.y;

                m->ref1 = strdup(it.key);
                m->ref2 = loc->ref2 ? strdup(loc->ref2) : NULL;

                m->next = (Location*)hm_get(&mirror, loc->ref1);
                hm_put(&mirror, loc->ref1, (uintptr_t)m);
            }

            // Mirror for ref2
            if (loc->z != 0) {
                Location *m = calloc(1, sizeof(*m));

                m->x = loc->z;
                m->y = loc->x;
                m->z = -loc->y;

                m->pos.x = -loc->pos.x;
                m->pos.y = -loc->pos.y;

                m->ref1 = strdup(it.key);
                m->ref2 = strdup(loc->ref1);

                m->next = (Location*)hm_get(&mirror, loc->ref2);
                hm_put(&mirror, loc->ref2, (uintptr_t)m);
            }
            loc = loc->next;
        }
    }

    // Now i just have to merge them... And then figure out where the GODDAMN
    // X is!!
    it = hm_iterator(&mirror);

    while (hm_it_next(&it)) {
        Location *head = (Location*)it.value;
        Location *tail = head;

        while (tail->next) tail = tail->next;
        tail->next = (Location*)hm_get(&hm, it.key);
        hm_put(&hm, it.key, (uintptr_t)head);
    }
    hm_destroy(&mirror);

    // Here we now have one hashmap that contains every single element, with
    // equations for relationship with every other node...


    printf("\t=== Part 2: ===\n");
    Location *X =(Location*)hm_get(&hm, "X");
    while(X){
        printf("The path start at %i,%i\n", X->pos.x, X->pos.y);
        X = X->next;
    }

    regfree(&preg);
    return 0;
}
