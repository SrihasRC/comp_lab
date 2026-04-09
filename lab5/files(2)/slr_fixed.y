%{
#include <stdio.h>
#include <stdlib.h>
int yylex();
int yyerror(const char *s);
void print_step(const char *s);
%}
%token ID
%start S
%%
S : E '\n'    { print_step("Reduce S → E"); printf("ACCEPT\n"); return 0; }
  ;
E : E '+' T   { print_step("Reduce E → E + T"); }
  | T         { print_step("Reduce E → T"); }
  ;
T : T '*' F   { print_step("Reduce T → T * F"); }
  | F         { print_step("Reduce T → F"); }
  ;
F : '(' E ')' { print_step("Reduce F → ( E )"); }
  | ID        { print_step("Reduce F → id"); }
  ;
%%
int main() {
    printf("Enter expression: ");
    if (yyparse() == 0) {
        return 0;
    } else {
        printf("REJECT\n");
        return 1;
    }
}
int yyerror(const char *s) {
    printf("SYNTAX ERROR\n");
    printf("REJECT\n");
    return 0;
}
void print_step(const char *s) {
    printf("%s\n", s);
}
