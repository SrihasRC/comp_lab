#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

/* Stack operations */
void push(char c) {
    stack[++top] = c;
}

char pop() {
    return stack[top--];
}

/* Check if terminal */
int isTerminal(char c) {
    return (c == 'i' || c == '+' || c == '*' || c == '(' || c == ')' || c == '$');
}

/*
Grammar:
E → TQ
Q → +TQ | ε
T → FR
R → *FR | ε
F → i | (E)
*/

/* Parsing table */
const char *table[5][6] = {
    /*  i      +       *      (      )      $   */
    { "TQ",  NULL,   NULL,  "TQ",   NULL,   NULL },  // E
    { NULL, "+TQ",   NULL,   NULL,   "ε",    "ε"  }, // Q
    { "FR",  NULL,   NULL,  "FR",   NULL,   NULL },  // T
    { NULL,  "ε",   "*FR",   NULL,   "ε",    "ε"  }, // R
    { "i",   NULL,   NULL,  "(E)",  NULL,   NULL }   // F
};

/* Row index for non-terminals */
int rowIndex(char nt) {
    switch (nt) {
        case 'E': return 0;
        case 'Q': return 1;
        case 'T': return 2;
        case 'R': return 3;
        case 'F': return 4;
    }
    return -1;
}

/* Column index for terminals */
int colIndex(char t) {
    switch (t) {
        case 'i': return 0;
        case '+': return 1;
        case '*': return 2;
        case '(': return 3;
        case ')': return 4;
        case '$': return 5;
    }
    return -1;
}

int main() {
    char input[MAX];
    int ip = 0;

    printf("Enter input string: ");
    scanf("%s", input);
    strcat(input, "$");

    /* Initialize stack */
    push('$');
    push('E');

    while (top >= 0) {
        char X = pop();
        char a = input[ip];

        /* Terminal */
        if (isTerminal(X)) {

            /* Accept condition */
            if (X == '$' && a == '$') {
                printf("String Accepted\n");
                return 0;
            }

            if (X == a)
                ip++;
            else {
                printf("Syntax Error\n");
                return 0;
            }
        }
        /* Non-terminal */
        else {
            int r = rowIndex(X);
            int c = colIndex(a);

            if (r == -1 || c == -1 || table[r][c] == NULL) {
                printf("Syntax Error\n");
                return 0;
            }

            /* Push production in reverse order */
            if (strcmp(table[r][c], "ε") != 0) {
                int len = strlen(table[r][c]);
                for (int i = len - 1; i >= 0; i--)
                    push(table[r][c][i]);
            }
        }
    }

    printf("Syntax Error\n");
    return 0;
}

