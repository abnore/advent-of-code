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

/* Simply press every button as many times as we can, making sure its under 9999
 * and we break out if we have seen the number. Then we will cover the most
 * numbers we can, but still be bounded reasonably
 * */
static void press_button(int *numbers, Button *b, int button_count, int curr_val)
{
    if (numbers[curr_val]) return;

    numbers[curr_val] = 1;

    for (int i = 0; i < button_count; i++) {
        Display d = {curr_val, b[i].num, b[i].alt_num};
        int v = b[i].func(d);

        if (v <= 9999) press_button(numbers, b, button_count, v);
    }
}

int pt2(FILE* fp){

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

    /* For part 2 we need a lot more numbers. */
    int numbers[10000] = {0};

    // =-=-=-=- Recursive call for permutations!
    press_button(numbers, b, button_count, 0);

    // We still just end with a simple summation
    int sum=0;
    for(int i=0; i<10000;i++)
        if(numbers[i]) sum += i;

    return sum;
}
