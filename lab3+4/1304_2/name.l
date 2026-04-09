%{
#include <stdio.h>
%}

%%
[a-zA-Z]+ { printf("Name: %s\n", yytext); }
\n
%%

int main() {
    yylex();
    return 0;
}

int yywrap() {
    return 1;
}