#include "main.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct node {
    struct node *next, *prev;
    char *num;
    int len;
} node;

typedef struct llist {
    node *head;
} llist;

// either empty list, and we create a new head.
// or we insert after b node
// or b is null, and we want to append to the list
// insert a after b, between b and b->next
// b - a - b->next
static void insert_node(llist *list, char *num, int len, node *b)
{
    node *a = malloc(sizeof(node));
    a->num = strndup(num, len);
    a->len = len;
    a->next = NULL;
    a->prev = NULL;

    if (list->head == NULL){
        list->head = a;
    } else if (b) {
        if (b->next) b->next->prev = a;
        a->next = b->next;
        a->prev = b;
        b->next = a;
    }
}

// remove a, free and cleanup
static void remove_node(node *a)
{
    if (a==NULL) return;
    // have node before me. hand off next/NULL
    if (a->prev) {
        a->prev->next = a->next;
        a->next->prev = a->prev;
    } else {
        // head - first in list
        a->next->prev = NULL;
    }
    if (a->num) free(a->num);
    free(a);
}

static void print_list(llist *list) {
    node* current = list->head;
    printf("[");
    while (current != NULL) {
        printf("%s",current->num);
        current = current->next;
        if(current != NULL) printf(", ");
    }
    printf("]"); printf("\n");
}

static void split(llist *list, node *a){
    char buf[BUFSIZ]={0};

    if (strcmp(a->num, "0")==0){
        a->num = strdup("1");
        a->len = 1;
    } else if (a->len%2 == 0){

        int mid = a->len / 2; // len of new
        int lo = mid - 1; // from 0 to this index
        int hi = mid; // from this index to len-1
        snprintf(buf, mid + 1, "%s", &a->num[hi]);

        // shaving off the zeros
        uint64_t clean = atol(buf);
        memset(buf, 0, BUFSIZ);
        sprintf(buf, "%llu", clean);

        insert_node(list, buf, strlen(buf), a);
        a->num[hi] = '\0';
        a->len = mid;

    } else {
        uint64_t new_num = atol(a->num) * 2024;

        memset(buf, 0, BUFSIZ);
        sprintf(buf, "%llu", new_num );
        int new_len = strlen(buf);

        free(a->num);
        a->num = strndup(buf, new_len);
        a->len = new_len;
    }
}

static void blink(llist *list){
    node *curr = list->head;
    while(curr){

        curr = curr->next;
    }
}


int pt1(FILE* fp){

    // read in line, removing new-line
    char *start=NULL; size_t cap=0;
    ssize_t n = getline(&start, &cap, fp); start[n-1]=0;

    printf("Initial line is <%s>\n", start);

    // first node of the linked list
    llist list = {NULL};
    node *curr = list.head;

    // process line
    int s_ptr=0;
    for(int i=0; i<n; i++)
    {
        // search up to space
        while(start[i] != ' ' && i+1 < n) i++;

        insert_node(&list, &start[s_ptr], (i-s_ptr), curr);
        curr = curr ? curr->next : list.head;

        s_ptr = i+1;
    }

    // insert_node(&list, "Testing",7, list.head);
    print_list(&list);
    int ROUNDS = 25;
    for(int i=0; i<ROUNDS; i++){
        curr = list.head;
        while (curr) {
            node *next = curr->next;
            split(&list, curr);
            curr = next;
        }
        // print_list(&list);
    }

    // figure out stone splitting
    curr = list.head;
    int stones=0;
    while (curr) {
        curr = curr->next;
        stones++;
    }


    // process the initial line
    return stones;
}
