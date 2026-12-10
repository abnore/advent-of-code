#include "main.h"
#include <stdlib.h>

int pt1(void)
{
    char *seed = "abcde";
    int start = 16;
    int length = 5;
    // char *seed = "gsvckrtf";
    // int start = 1476;
    // int length = 16;

    char *password = calloc(1,start+length+1);
    char *ch = password;
    while((*ch++ = *seed++)); // Copy without move the password pointer

    printf("%s\n", password);
    // printf("%s\n", &(*(password-=5)));

    // Naive algorithm
    int N=1, target=5;

    ch--;
    while(N <= target)
    {
        // printf("N=%i, %s\n",N, password);
        for(int j=2*N-2; j>=N-1; j--){
            if (ch >= password + start + length) break;
            *ch++ = password[j];
        }

        // printf("%s\n", password);
        N++;
    }

    // printf("%.*s\n", length, &password[start-1]);
    return 0;
}
