%{
#include "y.tab.h"
#include <string.h>
%}

%%

[A-Z]                   { yylval.symbol = yytext[0]; return NONTERMINAL; }
[a-z+*()$]              { yylval.symbol = yytext[0]; return TERMINAL; }
"->"                    { return ARROW; }
"|"                     { return OR; }
"\n"                    { return NEWLINE; }
[ \t]                   ;
.                       ;

%%

int yywrap() {
    return 1;
}
