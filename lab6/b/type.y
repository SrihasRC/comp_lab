%{
#include <stdio.h>
#include <string.h>

int yylex();
void yyerror(const char *s);

struct symbol {
    char name;
    char type[10];
} symtab[3];

char* get_type(char v)
{
    for(int i=0;i<3;i++)
        if(symtab[i].name == v)
            return symtab[i].type;
    return "error";
}

char result_type[10];

void compute_type(char a, char b)
{
    char *t1 = get_type(a);
    char *t2 = get_type(b);

    if(strcmp(t1,"int")==0 && strcmp(t2,"int")==0)
        strcpy(result_type,"int");

    else if(strcmp(t1,"float")==0 || strcmp(t2,"float")==0)
        strcpy(result_type,"float");

    else if(strcmp(t1,"char")==0 && strcmp(t2,"char")==0)
        strcpy(result_type,"char");

    else
        strcpy(result_type,"error");
}

void check_assignment(char var)
{
    char *t = get_type(var);

    if(strcmp(t,result_type)==0)
        printf("Valid assignment\nType of expression: %s\n", result_type);
    else
        printf("Type Error in assignment\n");
}

%}

%union {
    char c;
}

%token <c> ID
%token PLUS ASSIGN

%%

S : ID ASSIGN E { check_assignment($1); }
  ;

E : ID PLUS ID { compute_type($1,$3); }
  ;

%%

int main()
{
    printf("Enter variable and type (a int): ");
    scanf(" %c %s",&symtab[0].name,symtab[0].type);

    printf("Enter variable and type (b float): ");
    scanf(" %c %s",&symtab[1].name,symtab[1].type);

    printf("Enter variable and type (c float): ");
    scanf(" %c %s",&symtab[2].name,symtab[2].type);

    printf("Enter expression (example: c=a+b):\n");
    yyparse();

    return 0;
}

void yyerror(const char *s)
{
    printf("Invalid statement\n");
}
