%{
#include <stdio.h>
#include <stdlib.h>

int yylex(void);
int yyerror(char *s);
%}

%token NUMBER

%%
expr:
      expr '+' NUMBER   { $$ = $1 + $3; printf("Result = %d\n", $$); }
    | NUMBER            { $$ = $1; }
    ;
%%

int main() {
    printf("Enter expression: ");
    yyparse();
    return 0;
}

int yyerror(char *s) {
    printf("Error: %s\n", s);
    return 0;
}
