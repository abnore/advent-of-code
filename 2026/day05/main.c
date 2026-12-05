#include "main.h"

int main(int argc, char** argv)
{
    FILE *fp = fopen(argv[1], "r");

    int answer;

    answer = pt1(fp);
    if (answer) printf("Part 1: %d\n", answer);

    fseek(fp, 0, SEEK_SET);

    answer = pt2(fp);
    if (answer) printf("Part 2: %d\n", answer);

    fclose(fp);
    return 0;
}
