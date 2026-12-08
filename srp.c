#include<stdio.h>
#include<stdlib.h>
#include<string.h>

char input[100];
char stack[100];
int top = -1;
int i = 0;
/*Grammar:
E->E+E
E->E*E
E->id
*/

void display(char action[]){
    stack[top+1] = '\0';
    printf("%s\t%s\t\t%s\n",stack, input+i, action);
}

int main(){
    printf("Enter the input string : ");
    scanf("%s",input);
    printf("Stack\tInput\t\tAction\n");
    printf("---------------------------------------------------\n");
    stack[++top] = '$';
    display("Initial");

    while(input[i] != '\0'){
        stack[++top] = input[i++];
        display("Shift");

        while(1){
            if(top >= 1 && stack[top]=='i'){
                stack[top]='E';
                display("Reduce E->i");
            }else if(top >= 2 && stack[top-2] == 'E' && stack[top-1] == '*' && stack[top] == 'E'){
                top -= 2;
                stack[top] = 'E';
                display("Reduce E->E*E");
            }else if(top >= 2 && stack[top-2] == 'E' && stack[top-1] == '+' && stack[top] == 'E' && input[i]!='*'){
                top -= 2;
                stack[top] = 'E';
                display("Reduce E->E+E");
            }else{
                break;
            }
        }
    }
    if(input[i] == '\0' && stack[top]=='E'&& top==1){
        printf("Accepted\n");
    }else{
        printf("Rejected\n");
    }
    return 0;
}