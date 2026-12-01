#include "main.h"

int main(int argc, char** argv)
{
    char *path = argv[1];
    FILE *fp = fopen(path, "r");

    uint64_t answer;

    answer = (uint64_t)pt1(fp);
    if (answer) printf("Part 1: %llu\n", answer);

    fseek(fp, 0, SEEK_SET);

    answer = pt2(fp);
    if (answer) printf("Part 2: %llu\n", answer);

    fclose(fp);
    return 0;
}
