#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node 
{
    void *data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct 
{
    Node *head;
    Node *tail;
} List;

void push_back(List *list, void *value) 
{
    Node *n = malloc(sizeof(Node));
    n->data = value;
    n->next = NULL;
    n->prev = list->tail;

    if (list->tail) list->tail->next = n;
    else list->head = n;

    list->tail = n;
}

void print_list_forward(List *list) 
{
    printf("Pryamoy obhod: ");
    for (Node *current = list->head; current; current = current->next) 
    {
        printf("%s ", (char *)current->data);
    }
    printf("\n");
}

void print_list_backward(List *list) 
{
    printf("Obratnyy obhod: ");
    for (Node *current = list->tail; current; current = current->prev) 
    {
        printf("%s ", (char *)current->data);
    }
    printf("\n");
}

int main(void) 
{
    List list = {NULL, NULL};

    char *s1 = "Hello";
    char *s2 = "World";
    char *s3 = "from";
    char *s4 = "C";

    push_back(&list, s1);
    push_back(&list, s2);
    push_back(&list, s3);
    push_back(&list, s4);

    print_list_forward(&list);
    print_list_backward(&list);

    return 0;
}