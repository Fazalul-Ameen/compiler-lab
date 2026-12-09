#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char postfix[100];
char stack[100][10];
int top = -1;
int j = 0;
int temp = 1;

char t[10];
char arg1[100][10], arg2[100][10], result[100][10];
char op[100];
int count = 0;

int precedence(char ch)
{
    if (ch == '*' || ch == '/')
    {
        return 2;
    }
    else if (ch == '+' || ch == '-')
    {
        return 1;
    }

    return 0;
}

int main()
{
    char infix[100];
    int i;

    printf("Enter the infix expression: ");
    scanf("%99s", infix);

    /* Infix to postfix */

    for (i = 0; infix[i] != '\0'; i++)
    {
        char ch = infix[i];

        if ((ch >= 'A' && ch <= 'Z') ||
            (ch >= 'a' && ch <= 'z'))
        {
            postfix[j++] = ch;
        }
        else if (ch == '(')
        {
            stack[++top][0] = ch;
            stack[top][1] = '\0';
        }
        else if (ch == ')')
        {
            while (top != -1 && stack[top][0] != '(')
            {
                postfix[j++] = stack[top--][0];
            }

            if (top != -1)
            {
                top--;
            }
        }
        else
        {
            while (top != -1 &&
                   stack[top][0] != '(' &&
                   precedence(stack[top][0]) >= precedence(ch))
            {
                postfix[j++] = stack[top--][0];
            }

            stack[++top][0] = ch;
            stack[top][1] = '\0';
        }
    }

    while (top != -1)
    {
        postfix[j++] = stack[top--][0];
    }

    postfix[j] = '\0';

    printf("Postfix expression: %s\n", postfix);

    /* Postfix to quadruples */

    top = -1;

    printf("\nOP\tArg1\tArg2\tResult\n");

    for (i = 0; postfix[i] != '\0'; i++)
    {
        char ch = postfix[i];

        if ((ch >= 'A' && ch <= 'Z') ||
            (ch >= 'a' && ch <= 'z'))
        {
            stack[++top][0] = ch;
            stack[top][1] = '\0';
        }
        else
        {
            op[count] = ch;

            strcpy(arg2[count], stack[top--]);
            strcpy(arg1[count], stack[top--]);

            sprintf(t, "t%d", temp++);

            strcpy(result[count], t);

            printf("%c\t%s\t%s\t%s\n",
                   op[count],
                   arg1[count],
                   arg2[count],
                   result[count]);

            strcpy(stack[++top], t);

            count++;
        }
    }

    return 0;
}