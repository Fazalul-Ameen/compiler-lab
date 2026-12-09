%{

    #include<stdio.h>
    int yylex(void);
    void yyerror(const char *s);
%}

%%
S : 'a' '+' 'b'    {
    printf("Valid Expression\n");
    }
    ;
%%

void yyerror(const char *s){
    printf("Invalid expression\n");
}

int main(){
    printf("Enter the expression : ");
    yyparse();
    printf("Ended");
    return 0;
}