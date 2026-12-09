#include <stdio.h>
#include <string.h>

char postfix[100];
char stack[100][10];
int top = -1, j = 0, temp = 1, count = 0;

char arg1[100][10], arg2[100][10], result[100][10];
char op[100];

int precedence(char ch)
{
    if (ch == '*' || ch == '/')
        return 2;
    else if (ch == '+' || ch == '-')
        return 1;

    return 0;
}

int main()
{
    char infix[100];
    int i;

    printf("Enter infix expression: ");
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
                postfix[j++] = stack[top--][0];

            if (top != -1)
                top--;
        }
        else
        {
            while (top != -1 && stack[top][0] != '(' &&
                   precedence(stack[top][0]) >= precedence(ch))
                postfix[j++] = stack[top--][0];

            stack[++top][0] = ch;
            stack[top][1] = '\0';
        }
    }

    while (top != -1)
        postfix[j++] = stack[top--][0];

    postfix[j] = '\0';

    printf("\nPostfix: %s\n", postfix);

    /* Postfix to quadruples */

    top = -1;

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
            strcpy(arg2[count], stack[top--]);
            strcpy(arg1[count], stack[top--]);

            op[count] = ch;

            sprintf(result[count], "t%d", temp++);

            strcpy(stack[++top], result[count]);

            count++;
        }
    }

    printf("\nQUADRUPLES\n");
    printf("OP\tARG1\tARG2\tRESULT\n");

    for (i = 0; i < count; i++)
    {
        printf("%c\t%s\t%s\t%s\n",
               op[i], arg1[i], arg2[i], result[i]);
    }

    /* Code generation */

    printf("\nTARGET CODE\n");

    for (i = 0; i < count; i++)
    {
        printf("MOV R0, %s\n", arg1[i]);

        if (op[i] == '+')
            printf("ADD R0, %s\n", arg2[i]);
        else if (op[i] == '-')
            printf("SUB R0, %s\n", arg2[i]);
        else if (op[i] == '*')
            printf("MUL R0, %s\n", arg2[i]);
        else if (op[i] == '/')
            printf("DIV R0, %s\n", arg2[i]);

        printf("MOV %s, R0\n", result[i]);
    }

    return 0;
}