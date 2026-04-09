%{
#include <stdio.h>
#include <stdlib.h>
int a,b,flag=0;
%}

%%
[0-9]+ {
            if(flag==0)
            {
                a=atoi(yytext);
                flag=1;
            }
            else
            {
                b=atoi(yytext);
                printf("Sum = %d\n",a+b);
                flag=0;
            }
        }
\+      ;
\n      ;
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
