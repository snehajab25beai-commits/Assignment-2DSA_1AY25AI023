#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int capacity = 4, top = -1;
char *stack;

void push(char x)
{
    if (top == capacity - 1)
    {
        capacity *= 2;
        stack = realloc(stack, capacity * sizeof(char));
        printf("Stack grew to %d\n", capacity);
    }
    stack[++top] = x;
}

char pop()
{
    return stack[top--];
}

int isp(char x)
{
    if (x == '+' || x == '-') return 2;
    if (x == '*' || x == '/' || x == '%') return 4;
    if (x == '(') return 0;
    return 0;
}

int icp(char x)
{
    if (x == '+' || x == '-') return 1;
    if (x == '*' || x == '/' || x == '%') return 3;
    if (x == '(') return 5;
    return 0;
}

int main()
{
    char infix[100], postfix[100], x;
    int i, j = 0, balance = 0;
    int a, b, valstack[100], t = -1;

    stack = malloc(capacity * sizeof(char));

    printf("Enter infix expression: ");
    scanf("%s", infix);

    // Check parentheses
    for (i = 0; infix[i]; i++)
    {
        if (infix[i] == '(') balance++;
        if (infix[i] == ')') balance--;
        if (balance < 0) break;
    }

    if (balance != 0)
    {
        printf("Unbalanced expression\n");
        free(stack);
        return 0;
    }

    // Infix to postfix
    printf("\nConversion stack:\n");

    for (i = 0; infix[i]; i++)
    {
        x = infix[i];

        if (isdigit(x))
            postfix[j++] = x;

        else if (x == '(')
            push(x);

        else if (x == ')')
        {
            while (top != -1 && stack[top] != '(')
                postfix[j++] = pop();
            pop();
        }
        else
        {
            while (top != -1 && isp(stack[top]) >= icp(x))
                postfix[j++] = pop();

            push(x);
        }

        printf("Token: %c Stack: ", x);
        int k;
        for (k = 0; k <= top; k++)
            printf("%c ", stack[k]);
        printf("\n");
    }

    while (top != -1)
        postfix[j++] = pop();

    postfix[j] = '\0';

    printf("\nPostfix: ");
    for (i = 0; postfix[i]; i++)
        printf("%c ", postfix[i]);

    // Evaluate postfix
    printf("\n\nEvaluation stack:\n");

    for (i = 0; postfix[i]; i++)
    {
        x = postfix[i];

        if (isdigit(x))
            valstack[++t] = x - '0';

        else
        {
            b = valstack[t--];
            a = valstack[t--];

            switch (x)
            {
                case '+': valstack[++t] = a + b; break;
                case '-': valstack[++t] = a - b; break;
                case '*': valstack[++t] = a * b; break;
                case '/': valstack[++t] = a / b; break;
                case '%': valstack[++t] = a % b; break;
            }
        }

        printf("Token: %c Stack: ", x);
        int k;
        for (k = 0; k <= t; k++)
            printf("%d ", valstack[k]);
        printf("\n");
    }

    printf("\nResult = %d\n", valstack[t]);

    free(stack);
    return 0;
}
