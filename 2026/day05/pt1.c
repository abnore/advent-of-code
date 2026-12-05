#include "main.h"
#include <stdlib.h>
#include <ctype.h>

typedef struct{
    int value;
    int a;
    int b;
} Display;

/* [num] will append to diplay*/
static int append(Display d){
    return (d.value*10) + d.a;
}
/* [*num] will multiply */
static int mult(Display d){
    return (d.value*d.a);
}
/* [/num] will integer divide */
static int div_disp(Display d){
    return (d.value/d.a);
}
/* [a -> b] replaces a with b*/
static int replace(Display d){
    char temp[BUFSIZ]={0};
    sprintf(temp, "%i", d.value);
    int idx=0;
    while(temp[idx]){
        if (temp[idx] == (d.a+'0'))
            temp[idx] = (d.b+'0');
        idx++;
    }
    return atoi(temp);
}
/* [oct] treats display as decimal and convert to octal */
static int octal(Display d){
    char temp[BUFSIZ]={0};
    sprintf(temp, "%o",d.value);
    return atoi(temp);
}
/* [bksp] remove the rightmost digit, leaving 0 eventually */
static int bksp(Display d){
    d.a = 10;
    return div_disp(d);
}

/* Array of the functions defined above. We can now loop over them.
 * Only drawback is that we needed the same input into all, but we make an
 * object called Display that can have 0 values, and gets passed through.
 * */
static int (*microwave_buttons[6])(Display d) = {
    append, mult, div_disp, replace, octal, bksp
};

static char *button[6] = {
    "append", "mult", "div_disp", "replace", "octal", "bkps"
};

typedef struct{
    int num;
    int alt_num;
    int (*func)(Display d);
} Button;


enum {
    WAIT,
    ENTER,
    NUM,
    STAR,
    SLASH,
    ARROW,
    OCT,
    BKSP,
};
int pt1(FILE* fp){

    Display d = {0};
    Button b[10] = {0};

    int c;

    int state = 0;
    int button_count=0;

    /* FSM for reading in and loading the buttons */
    while( (c=fgetc(fp)) != EOF && c != '\n' ){

        switch(state){
            case WAIT:
                if( c == '[') state = ENTER;
                break;
            case ENTER:
                if( isdigit(c) ) {
                    state = NUM;
                    b[button_count].num = c - '0';
                }
                if ( c == '*') state = STAR;
                if ( c == 'o') state = OCT;
                if ( c == 'b') state = BKSP;
                if ( c == '/') state = SLASH;
                break;

            case NUM:
                if ( c== '-' ) state = ARROW;
                if ( c== ']' ) {
                    state = WAIT;
                    b[button_count++].func = append;
                }
                break;

            case STAR:
                b[button_count].num = c - '0';
                b[button_count++].func = mult;
                state = WAIT;
                break;

            case SLASH:
                b[button_count].num = c - '0';
                b[button_count++].func = div_disp;
                state = WAIT;
                break;

            case ARROW:
                if (isdigit(c)){
                    b[button_count].alt_num = c - '0';
                    b[button_count++].func = replace;
                    state = WAIT;
                }
                break;

            case OCT:
                b[button_count++].func = octal;
                state = WAIT;
                break;

            case BKSP:
                b[button_count++].func = bksp;
                state = WAIT;
                break;
        }
    }

    /* Lets just store the numbers indirectly as indexes, so 1 if present */
    int numbers[1000] = {0};

    // No need for recursion, the search space is small
    for (int i = 0; i < button_count; i++) {
        Display d1 = {0, b[i].num, b[i].alt_num};
        int v1 = b[i].func(d1);
        numbers[v1] = 1;

        for (int j = 0; j < button_count; j++) {
            Display d2 = {v1, b[j].num, b[j].alt_num};
            int v2 = b[j].func(d2);
            numbers[v2] = 1;

            for (int k = 0; k < button_count; k++) {
                Display d3 = {v2, b[k].num, b[k].alt_num};
                int v3 = b[k].func(d3);
                numbers[v3] = 1;
            }
        }
    }

    // And just a simple summation of which numbers have been seen
    int sum=0;
    for(int i=0; i<1000;i++)
        if(numbers[i]) sum += i;

    return sum;
}
