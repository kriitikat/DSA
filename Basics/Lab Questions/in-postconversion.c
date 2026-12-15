#include <stdio.h>
#include <ctype.h>

char st[100];
int top = -1;

void push(char x)
{
    st[++top] = x;
}

char pop()
{
    return st[top--];
}

int priority(char x)
{
    if (x == '^')
        return 3;
    else if (x == '*' || x == '/')
        return 2;
    else if (x == '+' || x == '-')
        return 1;
    else
        return 0;
}

int main()
{
    char in[100], post[100];
    int i, j = 0;

    printf("Enter infix expression: ");
    fgets(in, sizeof(in), stdin);

    for (i = 0; in[i] != '\0'; i++)
    {
        char x = in[i];

        if (x == ' ' || x == '\n')
            continue;

        if (isalnum(x))
        {
            post[j++] = x;
        }
        else if (x == '(')
        {
            push(x);
        }
        else if (x == ')')
        {
            while (top != -1 && st[top] != '(')
                post[j++] = pop();

            if (top != -1)
                pop();
        }
        else
        {
            while (top != -1 && st[top] != '(' &&
                  (priority(st[top]) > priority(x) ||
                  (priority(st[top]) == priority(x) && x != '^')))
            {
                post[j++] = pop();
            }

            push(x);
        }
    }

    while (top != -1)
        post[j++] = pop();

    post[j] = '\0';

    printf("Postfix expression: %s\t", post);

    return 0;
}