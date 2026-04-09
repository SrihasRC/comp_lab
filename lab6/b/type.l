%{
#include "y.tab.h"
%}

%%
[a-z]      { yylval.c = yytext[0]; return ID; }
"+"        { return PLUS; }
"="        { return ASSIGN; }
[ \t\n]    ;
.          ;
%%

int yywrap()
{
    return 1;
}
