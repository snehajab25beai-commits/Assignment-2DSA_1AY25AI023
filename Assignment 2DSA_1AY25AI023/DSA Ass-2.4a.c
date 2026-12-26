#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;

void insertFront(int x)
{
    struct node *p = malloc(sizeof(struct node));
    p->data = x;
    p->next = head;
    head = p;
}

void insertEnd(int x)
{
    struct node *p = malloc(sizeof(struct node));
    struct node *t;

    p->data = x;
    p->next = NULL;

    if (head == NULL)
    {
        head = p;
        return;
    }

    t = head;
    while (t->next != NULL)
        t = t->next;

    t->next = p;
}

void insertAfter(int key, int x)
{
    struct node *t = head;

    while (t != NULL && t->data != key)
        t = t->next;

    if (t == NULL)
    {
        printf("Key not found\n");
        return;
    }

    struct node *p = malloc(sizeof(struct node));
    p->data = x;
    p->next = t->next;
    t->next = p;
}

void deleteKey(int key)
{
    struct node *t = head, *prev = NULL;

    while (t != NULL && t->data != key)
    {
        prev = t;
        t = t->next;
    }

    if (t == NULL)
    {
        printf("Key not found\n");
        return;
    }

    if (prev == NULL)
        head = t->next;
    else
        prev->next = t->next;

    free(t);
}

void search(int key)
{
    struct node *t = head;

    while (t != NULL)
    {
        if (t->data == key)
        {
            printf("Element found\n");
            return;
        }
        t = t->next;
    }

    printf("Element not found\n");
}

void display()
{
    struct node *t = head;

    if (t == NULL)
    {
        printf("List empty\n");
        return;
    }

    while (t != NULL)
    {
        printf("%d -> ", t->data);
        t = t->next;
    }
    printf("NULL\n");
}

void length()
{
    struct node *t = head;
    int count = 0;

    while (t != NULL)
    {
        count++;
        t = t->next;
    }

    printf("Length = %d\n", count);
}

void reverse()
{
    struct node *prev = NULL;
    struct node *cur = head;
    struct node *next;

    while (cur != NULL)
    {
        next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }

    head = prev;
}

void concatenate()
{
    struct node *h2 = NULL, *t, *p;
    int n, x, i;

    printf("Enter number of elements in second list: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        scanf("%d", &x);

        p = malloc(sizeof(struct node));
        p->data = x;
        p->next = NULL;

        if (h2 == NULL)
            h2 = p;
        else
        {
            t = h2;
            while (t->next != NULL)
                t = t->next;
            t->next = p;
        }
    }

    if (head == NULL)
    {
        head = h2;
        return;
    }

    t = head;
    while (t->next != NULL)
        t = t->next;

    t->next = h2;
}

int main()
{
    int ch, x, key;

    while (1)
    {
        printf("\n1.Insert Front");
        printf("\n2.Insert End");
        printf("\n3.Insert After Key");
        printf("\n4.Delete Key");
        printf("\n5.Search");
        printf("\n6.Display");
        printf("\n7.Length");
        printf("\n8.Reverse");
        printf("\n9.Concatenate");
        printf("\n10.Exit\n");

        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                scanf("%d", &x);
                insertFront(x);
                break;

            case 2:
                scanf("%d", &x);
                insertEnd(x);
                break;

            case 3:
                scanf("%d%d", &key, &x);
                insertAfter(key, x);
                break;

            case 4:
                scanf("%d", &key);
                deleteKey(key);
                break;

            case 5:
                scanf("%d", &key);
                search(key);
                break;

            case 6:
                display();
                break;

            case 7:
                length();
                break;

            case 8:
                reverse();
                display();
                break;

            case 9:
                concatenate();
                display();
                break;

            case 10:
                return 0;
        }
    }
}
