#include "main.h"
#include "hash.h"
#include <regex.h>
#include <string.h>
#include <stdlib.h>

typedef enum {
    ABSOLUTE,
    RELATIVE,
    BETWEEN
} LocationType;

typedef struct {
    LocationType type;
    Vec2 pos;
    char *ref1;
    char *ref2;
} Location;

// Ok, this calls for recursion again, but simple this time!
static Vec2 find_location(hashmap *hm, const char* name )
{
    Location *path = (Location*)hm_get(hm, name);

    switch(path->type){
        case ABSOLUTE:
            return path->pos; // base case!

        case RELATIVE: {
            Vec2 pos = find_location(hm, path->ref1);
            return (Vec2){
                .x = path->pos.x + pos.x,
                .y = path->pos.y + pos.y
            };
        }
        case BETWEEN: {
            Vec2 pos1 = find_location(hm, path->ref1);
            Vec2 pos2 = find_location(hm, path->ref2);

            return (Vec2){
                .x = (pos1.x + pos2.x)/2,
                .y = (pos1.y + pos2.y)/2
            };
        }
    }
}

int pt1(FILE* fp)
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

    while ((n = getline(&line, &cap, fp)) != -1)
    {
        if (regexec(&preg, line, nmatch, pmatch, 0) != 0) continue;

        Location *loc = calloc(1, sizeof(*loc));
        char *name = capture(line, pmatch[1]);

        if (pmatch[4].rm_so != -1) {
            loc->type = RELATIVE;
            loc->ref1 = capture(line, pmatch[4]);

            sscanf(line + pmatch[2].rm_so, "%d,%d", &loc->pos.x, &loc->pos.y);

        } else if (pmatch[5].rm_so != -1) {
            loc->type = BETWEEN;
            loc->ref1 = capture(line, pmatch[5]);
            loc->ref2 = capture(line, pmatch[6]);

        } else {
            loc->type = ABSOLUTE;
            sscanf(line + pmatch[3].rm_so, "%d,%d", &loc->pos.x, &loc->pos.y);
        }

        hm_put(&hm, name, (uintptr_t)loc);
        free(name);
    }

    // Location *shovel = (Location*)hm_get(&hm, "SHOVEL");
    //
    // printf("Starting at Shovel, where is the next location?\n");
    // printf("Shovel has location type: ");
    // switch(shovel->type){
    //     case ABSOLUTE:
    //         printf("%s\n", "absolute");
    //         break;
    //     case RELATIVE:
    //         printf("%s\n", "relative");
    //         break;
    //     case BETWEEN:
    //         printf("%s\n", "between");
    //         break;
    // }

    Vec2 shovel_location = find_location(&hm, "SHOVEL");
    printf("\t=== Part 1: ===\n");
    printf("The shovel is at %i,%i\n", shovel_location.x, shovel_location.y);

    regfree(&preg);
    return 0;
}
