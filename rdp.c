/*Recursive descent parser for the grammar :
S->cS'
S'->abS'|e
*/

#include<stdio.h>
#include<stdlib.h>
char input[100];
int pos = 0;
int step = 0;

void S();
void Sp();
void match(char ch);

void match(char ch){
    if(ch == input[pos]){
        printf("%d\t%s\t\t Match %c\n",++step,input+pos, ch);
        pos++;
    }else{
        printf("String rejected\n");
        exit(0);
    }
}

void S(){
    printf("%d\t%s\t\tS->cS'\n",++step, input+pos);
    match('c');
    Sp();
}

void Sp(){
    if(input[pos]=='a'){
        printf("%d\t%s\t\tS'->abS'\n",++step, input+pos);
        match('a');
        match('b');
        Sp();
    }else if(input[pos]=='\0'){
        printf("%d\t%s\t\tS->e\n",++step, input+pos);
    }else{
        printf("String rejected\n");
        exit(0);
    }
}

int main(){
    printf("Enter input string : ");
    scanf("%s",input);
    printf("Step\tInput remaining\t\tAction\n");
    printf("-----------------------------------------------------\n");
    S();
    if(input[pos] == '\0'){
        printf("String Accepted.\n");
    }else{
        printf("String not accepted.\n");
    }
    return 0;
}

