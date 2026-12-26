#include <stdio.h>
#include <stdlib.h>

struct node
{
    int row, col, tag;

    union
    {
        int value;
        struct node *next;
    } u;

    struct node *right, *down;
};

struct node *head[20];

int main()
{
    int rows, cols, terms;
    int i, r, c, v, sum;
    int count = 0;

    struct node *p, *q;

    printf("Enter rows, columns and terms: ");
    scanf("%d%d%d", &rows, &cols, &terms);

    int n = rows > cols ? rows : cols;

    // Create head nodes
    for (i = 0; i < n; i++)
    {
        head[i] = malloc(sizeof(struct node));
        head[i]->tag = 1;
        head[i]->right = head[i];
        head[i]->down = head[i];
        count++;
    }

    // Read non-zero elements
    for (i = 0; i < terms; i++)
    {
        printf("Enter row, column and value: ");
        scanf("%d%d%d", &r, &c, &v);

        if (r < 0 || r >= rows ||
            c < 0 || c >= cols || v == 0)
        {
            printf("Invalid entry\n");
            return 0;
        }

        p = malloc(sizeof(struct node));
        p->row = r;
        p->col = c;
        p->tag = 0;
        p->u.value = v;
        p->right = NULL;
        p->down = NULL;
        count++;

        // Insert into row list
        q = head[r];

        while (q->right != head[r])
            q = q->right;

        q->right = p;
        p->right = head[r];

        // Insert into column list in row order
        q = head[c];

        while (q->down != head[c] &&
               q->down->row < r)
            q = q->down;

        p->down = q->down;
        q->down = p;
    }

    // Display matrix
    printf("\nSparse Matrix:\n");

    for (r = 0; r < rows; r++)
    {
        q = head[r]->right;

        for (c = 0; c < cols; c++)
        {
            if (q != head[r] && q->col == c)
            {
                printf("%4d", q->u.value);
                q = q->right;
            }
            else
                printf("%4d", 0);
        }

        printf("\n");
    }

    printf("\nNumber of nodes = %d\n", count);

    printf("Expected nodes = %d\n", n + terms + 1);

    // Column sums
    printf("\nColumn sums:\n");

    for (c = 0; c < cols; c++)
    {
        sum = 0;
        q = head[c]->down;

        while (q != head[c])
        {
            sum += q->u.value;
            q = q->down;
        }

        printf("Column %d sum = %d\n", c, sum);
    }

    return 0;
}
