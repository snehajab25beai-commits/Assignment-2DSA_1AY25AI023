#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node
{
    char data;
    struct node *next;
};

struct node *push(struct node *top, char x)
{
    struct node *p = malloc(sizeof(struct node));

    p->data = x;
    p->next = top;

    return p;
}

struct node *insert(struct node *rear, char x)
{
    struct node *p = malloc(sizeof(struct node));

    p->data = x;
    p->next = NULL;

    if (rear != NULL)
        rear->next = p;

    return p;
}

int main()
{
    struct node *top = NULL;
    struct node *front = NULL;
    struct node *rear = NULL;
    struct node *p;

    char word[50];
    int i, flag = 1;

    printf("Enter a word: ");
    scanf("%s", word);

    for (i = 0; word[i]; i++)
    {
        top = push(top, word[i]);

        p = malloc(sizeof(struct node));
        p->data = word[i];
        p->next = NULL;

        if (front == NULL)
            front = rear = p;
        else
        {
            rear->next = p;
            rear = p;
        }
    }

    while (top != NULL && front != NULL)
    {
        if (top->data != front->data)
            flag = 0;

        p = top;
        top = top->next;
        free(p);

        p = front;
        front = front->next;
        free(p);
    }

    if (flag)
        printf("Palindrome\n");
    else
        printf("Not a palindrome\n");

    return 0;
}
