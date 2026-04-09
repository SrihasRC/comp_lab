%{
#include <stdio.h>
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

"/\\*" {COMMENT=1; printf("\n\tCOMMENT START");}
"\\*/" {COMMENT=0; printf("\n\tCOMMENT END");}

{identifier}(\[[0-9]*\])? {if(!COMMENT) printf("\n\t%s is an IDENTIFIER", yytext);}

\".*\" {if(!COMMENT) printf("\n\t%s is a STRING", yytext);}

[0-9]+ {if(!COMMENT) printf("\n\t%s is a NUMBER", yytext);}

\( {if(!COMMENT) ECHO;}
\) {if(!COMMENT) ECHO;}

= {if(!COMMENT) printf("\n\t%s is an ASSIGNMENT OPERATOR", yytext);}

\<=|>=|==|<|> {if(!COMMENT) printf("\n\t%s is a RELATIONAL OPERATOR", yytext);}

%%
int main(int argc, char **argv)
{
FILE *file;
file = fopen("add.c","r");
if(file)
{
yyin = file;
freopen("output.txt","w",stdout);
yylex();
fclose(file);
}
return 0;
}

int yywrap()
{
return 1;
}
