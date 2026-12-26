#include <stdio.h>
#include <stdlib.h>

struct Job
{
    int id;
    char name[30];
};

struct Job *q;
int front = 0, rear = -1;
int count = 0, capacity = 4;

void addJob()
{
    struct Job *temp;
    int i, newcap;

    if (count == capacity)
    {
        newcap = capacity * 2;
        temp = malloc(newcap * sizeof(struct Job));

        for (i = 0; i < count; i++)
            temp[i] = q[(front + i) % capacity];

        free(q);
        q = temp;

        capacity = newcap;
        front = 0;
        rear = count - 1;

        printf("Queue resized to %d\n", capacity);
    }

    rear = (rear + 1) % capacity;

    printf("Enter job ID: ");
    scanf("%d", &q[rear].id);

    printf("Enter job name: ");
    scanf("%s", q[rear].name);

    count++;
}

void processJob()
{
    if (count == 0)
    {
        printf("Queue is empty\n");
        return;
    }

    printf("Processed Job: %d %s\n",
           q[front].id, q[front].name);

    front = (front + 1) % capacity;
    count--;

    if (count == 0)
    {
        front = 0;
        rear = -1;
    }
}

void display()
{
    int i;

    if (count == 0)
    {
        printf("Queue is empty\n");
        return;
    }

    printf("Jobs in queue:\n");

    for (i = 0; i < count; i++)
    {
        int k = (front + i) % capacity;
        printf("%d %s\n", q[k].id, q[k].name);
    }

    printf("Front = %d\n", front);
    printf("Rear = %d\n", rear);
    printf("Capacity = %d\n", capacity);
}

int main()
{
    int ch;

    q = malloc(capacity * sizeof(struct Job));

    while (1)
    {
        printf("\n1.Add Job\n2.Process Job\n");
        printf("3.Display\n4.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1: addJob(); break;
            case 2: processJob(); break;
            case 3: display(); break;

            case 4:
                free(q);
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
