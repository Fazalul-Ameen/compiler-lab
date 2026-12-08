#include<stdio.h>
#include<stdlib.h>
char input[100];
int pos = 0;
int step = 0;

/*Grammar :
E->TE'
E'->+TE'|e
T->FT'
T'->*FT'|e
F->(E)|id

*/

void  E();
void Ep();
void T();
void Tp();
void F();
void match(char ch);

void match(char ch){
    if(input[pos]==ch){
        printf("%d\t%s\t\tMatch %c\n ",++step,input+pos,ch);
        pos++;
    }else{
        printf("String rejected.\n");
        exit(0);
    }
}

void E(){
    printf("%d\t%s\t\tE->TE'\n",++step,input+pos);
    T();
    Ep();
}

void Ep(){
    if(input[pos]=='+'){
        printf("%d\t%s\t\tE'->+TE'\n",++step,input+pos);
        match('+');
        T();
        Ep();
    }else if(input[pos]==')' || input[pos] == '\0'){
        printf("%d\t%s\t\tE'->e\n",++step,input+pos);
    }else{
        printf("String rejected.\n");
        exit(0);
    }
}

void T(){
    printf("%d\t%s\t\tT->FT'\n",++step,input+pos);
    F();
    Tp();
}

void Tp(){
    if(input[pos] == '*'){
        printf("%d\t%s\t\tT'->*FT'\n",++step,input+pos);
        match('*');
        F();
        Tp();
    }else if(input[pos]==')' || input[pos] == '+' || input[pos]=='\0'){
        printf("%d\t%s\t\tT'->e\n",++step,input+pos);
    }else{
        printf("String rejected.\n");
        exit(0);
    }
}

void F(){
    if(input[pos]=='i'){
        printf("%d\t%s\t\tF->id\n",++step,input+pos);
        match('i');
    }else if(input[pos]=='('){
        printf("%d\t%s\t\tF->(E)\n",++step,input+pos);
        match('(');
        E();
        match(')');
    }else{
        printf("String rejected.\n");
        exit(0);
    }
}

int main(){
    printf("Enter the input string : ");
    scanf("%s",input);
    printf("Step\tRemaining input\t\tAction\n");
    printf("--------------------------------------------------\n");
    E();

    if(input[pos]=='\0'){
        printf("String Accepted.\n");
    }else{
        printf("String Rejected\n");
    }
    return 0;
}