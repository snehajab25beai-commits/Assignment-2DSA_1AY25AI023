#include <stdio.h>

#define SIZE 12
#define N 3

int memory[SIZE];
int top[N], boundary[N];

void display()
{
    int i;

    printf("\nTop: ");
    for (i = 0; i < N; i++)
        printf("%d ", top[i]);

    printf("\nBoundary: ");
    for (i = 0; i < N; i++)
        printf("%d ", boundary[i]);

    printf("\nMemory: ");
    for (i = 0; i < SIZE; i++)
    {
        if (memory[i] == -1)
            printf("_ ");
        else
            printf("%d ", memory[i]);
    }
    printf("\n");
}

int stack_full(int s)
{
    int i, j;

    // Check free space on right
    if (boundary[N-1] < SIZE-1)
    {
        for (i = SIZE-1; i > top[s]; i--)
            memory[i] = memory[i-1];

        for (i = s+1; i < N; i++)
        {
            top[i]++;
            boundary[i]++;
        }

        boundary[s]++;
        return 1;
    }

    // Check free space on left
    if (boundary[0] > 0 && s > 0)
    {
        for (i = 0; i < top[s]; i++)
            memory[i] = memory[i+1];

        for (i = 0; i < s; i++)
        {
            top[i]--;
            boundary[i]--;
        }

        return 1;
    }

    return 0;
}

void push(int s, int x)
{
    if (s < 0 || s >= N)
    {
        printf("Invalid stack\n");
        return;
    }

    if (top[s] == boundary[s])
    {
        if (!stack_full(s))
        {
            printf("Memory full\n");
            return;
        }
    }

    memory[++top[s]] = x;
    display();
}

void delete(int s)
{
    if (s < 0 || s >= N || top[s] == (s == 0 ? -1 : boundary[s-1]))
    {
        printf("Stack empty\n");
        return;
    }

    memory[top[s]--] = -1;
    display();
}

int main()
{
    int i, s, ch, x;

    for (i = 0; i < SIZE; i++)
        memory[i] = -1;

    for (i = 0; i < N; i++)
    {
        boundary[i] = ((i+1)*SIZE/N)-1;
        top[i] = (i == 0) ? -1 :
                 ((i*SIZE/N)-1);
    }

    while (1)
    {
        printf("\n1.Push 2.Delete 3.Display 4.Exit\n");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter stack number and item: ");
                scanf("%d%d", &s, &x);
                push(s, x);
                break;

            case 2:
                printf("Enter stack number: ");
                scanf("%d", &s);
                delete(s);
                break;

            case 3:
                display();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
