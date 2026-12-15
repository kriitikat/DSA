
#include <stdio.h>
#include <ctype.h>

int st[100];
int top = -1;

void push(int x)
{
    st[++top] = x;
}

int pop()
{
    return st[top--];
}

int main()
{
    char post[100];
    int i, a, b, result;

    printf("Enter postfix expression: ");
    scanf("%s", post);

    for (i = 0; post[i] != '\0'; i++)
    {
        if (isdigit(post[i]))
        {
            push(post[i] - '0');
        }
        else
        {
            b = pop();
            a = pop();

            switch (post[i])
            {
                case '+':
                    result = a + b;
                    break;

                case '-':
                    result = a - b;
                    break;

                case '*':
                    result = a * b;
                    break;

                case '/':
                    if (b == 0)
                    {
                        printf("Division by zero!");
                        return 0;
                    }
                    result = a / b;
                    break;

                case '^':
                    result = 1;

                    while (b > 0)
                    {
                        result = result * a;
                        b--;
                    }
                    break;

                default:
                    printf("Invalid operator!");
                    return 0;
            }

            push(result);
        }
    }

    if (top == 0)
        printf("Result = %d\n", pop());
    else
        printf("Invalid expression!");

    return 0;
}
