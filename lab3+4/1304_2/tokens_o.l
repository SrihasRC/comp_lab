%{
#include<stdio.h>
int COMMENT=0;
%}
identifier [a-zA-Z][a-zA-Z0-9]*
%%
#.* {printf("\n%s is a preprocessor directive", yytext);}
int |
float |
char |
if |
break |
continue |
void |
switch |
return |
else |
goto {printf("\n\t%s is a keyword", yytext);}
"\*" {COMMENT=1;} {printf("\n\t%s is a COMMENT", yytext);}
{identifier}(\[[0-9]*\])? {if(!COMMENT) printf("\n\t%s IDENTIFIER", yytext);} 
\".*\" {if(!COMMENT)printf("\n\t%s is a STRING", yytext);} 
[0-9]+ {if(!COMMENT)printf("\n\t%s is a NUMBER", yytext);} 
\)(\:)? {if(!COMMENT)printf("\n\t"); ECHO;printf("\n);}
\( ECHO;
= {if(!COMMENT)printf("\n\t%s is an ASSIGNMENT OPERATOR", yytext);}
\<= |
|>= |
|< |
== |
|> {if(!COMMENT)printf("\n\t%s is a RELATIONAL OPERATOR", yytext);}
%%
int main(int argc, char **argv)
{
FILE *file;
file = fopen("var.c","r");
}
)
}