#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Token codes (same as lex) */
#define ID   1
#define PLUS 2
#define MUL  3
#define LP   4
#define RP   5
#define END  0   /* EOF */

/* Stack */
int stack[200];
int top = -1;

/* Production rules */
int prod_len[] = {0,3,1,3,1,3,1};
char prod_lhs[] = {'\0','E','E','T','T','F','F'};

/*
1: E → E + T
2: E → T
3: T → T * F
4: T → F
5: F → ( E )
6: F → id
*/

/* ACTION table */
char *ACTION[12][6] = {
/* ID    +      *      (      )      $ */
{"s5",  "",     "",     "s4",  "",     ""},
{"",    "s6",   "",     "",    "",     "acc"},
{"",    "r2",   "s7",   "",    "r2",   "r2"},
{"",    "r4",   "r4",   "",    "r4",   "r4"},
{"s5",  "",     "",     "s4",  "",     ""},
{"",    "r6",   "r6",   "",    "r6",   "r6"},
{"s5",  "",     "",     "s4",  "",     ""},
{"s5",  "",     "",     "s4",  "",     ""},
{"",    "s6",   "",     "",    "s11",  ""},
{"",    "r1",   "s7",   "",    "r1",   "r1"},
{"",    "r3",   "r3",   "",    "r3",   "r3"},
{"",    "r5",   "r5",   "",    "r5",   "r5"}
};

/* GOTO table */
int GOTO[12][3] = {
/* E  T  F */
{1, 2, 3},
{-1,-1,-1},
{-1,-1,-1},
{-1,-1,-1},
{8, 2, 3},
{-1,-1,-1},
{-1, 9, 3},
{-1,-1,10},
{-1,-1,-1},
{-1,-1,-1},
{-1,-1,-1},
{-1,-1,-1}
};

int token_col(int t) {
    switch (t) {
        case ID:   return 0;
        case PLUS: return 1;
        case MUL:  return 2;
        case LP:   return 3;
        case RP:   return 4;
        case END:  return 5;
    }
    return -1;
}

int nt_col(char nt) {
    switch (nt) {
        case 'E': return 0;
        case 'T': return 1;
        case 'F': return 2;
    }
    return -1;
}

void push(int x) { stack[++top] = x; }
int pop() { return stack[top--]; }

extern int yylex();

int main() {
    int lookahead;

    push(0);
    lookahead = yylex();

    while (1) {
        int state = stack[top];
        int col = token_col(lookahead);

        if (col == -1) {
            printf("Syntax Error\n");
            return 0;
        }

        char *act = ACTION[state][col];

        if (strcmp(act, "acc") == 0) {
            printf("String Accepted\n");
            return 0;
        }

        if (act[0] == 's') {
            int next = atoi(act + 1);
            printf("Shift %d\n", next);
            push(lookahead);
            push(next);
            lookahead = yylex();
        }
        else if (act[0] == 'r') {
            int prod = atoi(act + 1);
            int len = prod_len[prod] * 2;

            printf("Reduce by rule %d\n", prod);
            while (len--) pop();

            int st = stack[top];
            char lhs = prod_lhs[prod];
            int goto_state = GOTO[st][nt_col(lhs)];

            push(lhs);
            push(goto_state);
        }
        else {
            printf("Syntax Error\n");
            return 0;
        }
    }
}
