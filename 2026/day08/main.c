#include "main.h"

int main(int argc, char** argv)
{
    int answer;

    answer = pt1();
    if (answer) printf("Part 1: %d\n", answer);
    answer = pt2();
    if (answer) printf("Part 2: %d\n", answer);

    return 0;
}
