%{
    #include "y.tab.h"
    #include <stdlib.h>
%}
%%
[a-zA-Z]+ return VARIABLE;
[0-9]+ return NUMBER;
[\t] ;
[\n] return 0;
. return yytext[0];
%%

int yywrap() {
    return 1;
}