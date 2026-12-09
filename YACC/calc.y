%{
    #include<stdio.h>
    int yylex(void);
    void yyerror(const char *s);
%}

%token NUMBER
%left '+' '-'
%left '*' '/'

%%
input : E '\n'{
    printf("Result : %d\n",$1);
};
E : E '+' E{
    $$ = $1 + $3;
} | E '-' E{
    $$ = $1 - $3;
} | E '*' E{
    $$ = $1 * $3;
} | E '/' E{
    $$ = $1 /$3;
} | '(' E ')'{
    $$ = $2;
} | NUMBER{
    $$ = $1;
};

%%

void yyerror(const char *s){
    printf("Invalid operation\n");
    
}

int main(){
    printf("Enter an expression : ");
    yyparse();
    return 0;
}