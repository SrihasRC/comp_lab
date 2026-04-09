%{
#include <stdio.h>
int a,b;
%}

%%
[0-9]+        { a = atoi(yytext); }
\+            ;
[0-9]+        { b = atoi(yytext); printf("Sum = %d\n", a + b); }
\n            ;
%%

int main()
{
    yylex();
    return 0;
}

int yywrap()
{
    return 1;
}
