#pragma once
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <regex.h>

typedef struct {
    int x, y;
} Vec2;

// Helper to duplicate just the match group in the line from getline();
// This will allocate memory, and the pointer needs to be freed. Or dont, who
// cares...
static char *capture(char *line, regmatch_t match) {
    if (match.rm_so == -1) return NULL;
    return strndup(line + match.rm_so, match.rm_eo - match.rm_so);
}

int pt1(FILE* fp);
int pt2(FILE* fp);
