%{
    #include "y.tab.h"

%}
%%
a   {return 'a';}
'+'   {return '+';}
b   {return 'b';}
\n  {return 0;}
[ \t]   ; 
.   {return yytext[0];}
%%

int yywrap(){
    return 1;
}