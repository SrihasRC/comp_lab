#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROD 50
#define MAX_RHS  20
#define MAX_STATES 50
#define MAX_ITEMS 50
#define MAX_STACK 100

/* ---------- Structures ---------- */
typedef struct {
    char lhs;
    char rhs[MAX_RHS];
} Production;

typedef struct {
    int prod;
    int dot;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} State;

/* ---------- Globals ---------- */
Production P[MAX_PROD];
int prodCount = 0;

State states[MAX_STATES];
int stateCount = 0;

char terminals[20], nonterminals[20];
int tCount = 0, ntCount = 0;

int ACTION[MAX_STATES][128];
int GOTO[MAX_STATES][128];

int FIRST[128][128];
int FOLLOW[128][128];

/* ---------- Utility ---------- */
int is_terminal(char c) {
    return !isupper(c);
}

void add_terminal(char c) {
    for (int i = 0; i < tCount; i++)
        if (terminals[i] == c) return;
    terminals[tCount++] = c;
}

void add_nonterminal(char c) {
    for (int i = 0; i < ntCount; i++)
        if (nonterminals[i] == c) return;
    nonterminals[ntCount++] = c;
}

/* ---------- Grammar Input ---------- */
void read_grammar(char *file) {
    FILE *fp = fopen(file, "r");
    if (!fp) { printf("File error\n"); exit(1); }

    char line[100];
    while (fgets(line, 100, fp)) {
        P[prodCount].lhs = line[0];
        add_nonterminal(line[0]);

        int k = 0;
        for (int i = 3; line[i] && line[i] != '\n'; i++) {
            if (line[i] != ' ') {
                P[prodCount].rhs[k++] = line[i];
                if (is_terminal(line[i])) add_terminal(line[i]);
                else add_nonterminal(line[i]);
            }
        }
        P[prodCount].rhs[k] = '\0';
        prodCount++;
    }
    fclose(fp);
    add_terminal('$');
}

/* ---------- FIRST ---------- */
void compute_first() {
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int i = 0; i < prodCount; i++) {
            char A = P[i].lhs;
            char X = P[i].rhs[0];

            if (is_terminal(X)) {
                if (!FIRST[A][X]) {
                    FIRST[A][X] = 1;
                    changed = 1;
                }
            } else {
                for (int c = 0; c < 128; c++) {
                    if (FIRST[X][c] && !FIRST[A][c]) {
                        FIRST[A][c] = 1;
                        changed = 1;
                    }
                }
            }
        }
    }
}

/* ---------- FOLLOW ---------- */
void compute_follow() {
    FOLLOW[P[0].lhs]['$'] = 1;

    int changed = 1;
    while (changed) {
        changed = 0;
        for (int i = 0; i < prodCount; i++) {
            char *rhs = P[i].rhs;
            for (int j = 0; rhs[j]; j++) {
                if (isupper(rhs[j])) {
                    if (rhs[j+1]) {
                        char X = rhs[j+1];
                        if (is_terminal(X)) {
                            if (!FOLLOW[rhs[j]][X]) {
                                FOLLOW[rhs[j]][X] = 1;
                                changed = 1;
                            }
                        } else {
                            for (int c = 0; c < 128; c++) {
                                if (FIRST[X][c] && !FOLLOW[rhs[j]][c]) {
                                    FOLLOW[rhs[j]][c] = 1;
                                    changed = 1;
                                }
                            }
                        }
                    } else {
                        for (int c = 0; c < 128; c++) {
                            if (FOLLOW[P[i].lhs][c] && !FOLLOW[rhs[j]][c]) {
                                FOLLOW[rhs[j]][c] = 1;
                                changed = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}

/* ---------- Closure ---------- */
void closure(State *s) {
    int added = 1;
    while (added) {
        added = 0;
        for (int i = 0; i < s->count; i++) {
            Item it = s->items[i];
            char *rhs = P[it.prod].rhs;

            if (it.dot < strlen(rhs) && isupper(rhs[it.dot])) {
                char B = rhs[it.dot];
                for (int p = 0; p < prodCount; p++) {
                    if (P[p].lhs == B) {
                        int exists = 0;
                        for (int k = 0; k < s->count; k++)
                            if (s->items[k].prod == p && s->items[k].dot == 0)
                                exists = 1;
                        if (!exists) {
                            s->items[s->count++] = (Item){p, 0};
                            added = 1;
                        }
                    }
                }
            }
        }
    }
}

/* ---------- GOTO ---------- */
State go_to(State *s, char X) {
    State n; n.count = 0;
    for (int i = 0; i < s->count; i++) {
        Item it = s->items[i];
        if (P[it.prod].rhs[it.dot] == X) {
            n.items[n.count++] = (Item){it.prod, it.dot + 1};
        }
    }
    closure(&n);
    return n;
}

int same(State *a, State *b) {
    if (a->count != b->count) return 0;
    for (int i = 0; i < a->count; i++) {
        int found = 0;
        for (int j = 0; j < b->count; j++)
            if (a->items[i].prod == b->items[j].prod &&
                a->items[i].dot == b->items[j].dot)
                found = 1;
        if (!found) return 0;
    }
    return 1;
}

/* ---------- Build States ---------- */
void build_states() {
    states[0].items[0] = (Item){0,0};
    states[0].count = 1;
    closure(&states[0]);
    stateCount = 1;

    for (int i = 0; i < stateCount; i++) {
        for (int c = 0; c < 128; c++) {
            State n = go_to(&states[i], c);
            if (n.count == 0) continue;

            int exists = -1;
            for (int k = 0; k < stateCount; k++)
                if (same(&states[k], &n)) exists = k;

            if (exists == -1) {
                states[stateCount] = n;
                GOTO[i][c] = stateCount;
                stateCount++;
            } else {
                GOTO[i][c] = exists;
            }
        }
    }
}

/* ---------- Parsing Table ---------- */
void build_table() {
    for (int i = 0; i < MAX_STATES; i++)
        for (int j = 0; j < 128; j++)
            ACTION[i][j] = -1;

    build_states();

    for (int i = 0; i < stateCount; i++) {
        for (int j = 0; j < states[i].count; j++) {
            Item it = states[i].items[j];
            char *rhs = P[it.prod].rhs;

            if (it.dot < strlen(rhs)) {
                char a = rhs[it.dot];
                if (is_terminal(a))
                    ACTION[i][a] = GOTO[i][a];
            } else {
                if (it.prod == 0)
                    ACTION[i]['$'] = 9999;
                else {
                    for (int c = 0; c < 128; c++)
                        if (FOLLOW[P[it.prod].lhs][c])
                            ACTION[i][c] = -it.prod;
                }
            }
        }
    }
}

/* ---------- Parse Input ---------- */
void parse(char *input) {
    int stack[MAX_STACK], top = 0;
    stack[top] = 0;
    strcat(input, "$");
    int ip = 0;

    printf("\nSTACK\tINPUT\tACTION\n");
    printf("----------------------------\n");

    while (1) {
        int s = stack[top];
        char a = input[ip];
        int act = ACTION[s][a];

        printf("[");
        for (int i = 0; i <= top; i++) printf("%d ", stack[i]);
        printf("]\t%s\t", &input[ip]);

        if (act > 0) {
            printf("SHIFT %d\n", act);
            stack[++top] = act;
            ip++;
        } else if (act < 0) {
            int p = -act;
            printf("REDUCE %c->%s\n", P[p].lhs, P[p].rhs);
            top -= strlen(P[p].rhs);
            stack[++top] = GOTO[stack[top-1]][P[p].lhs];
        } else if (act == 9999) {
            printf("ACCEPT\n");
            return;
        } else {
            printf("ERROR\n");
            return;
        }
    }
}

/* ---------- Main ---------- */
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s grammar.txt\n", argv[0]);
        return 1;
    }

    read_grammar(argv[1]);
    compute_first();
    compute_follow();
    build_table();

    char input[100];
    printf("Enter input string: ");
    scanf("%s", input);
    parse(input);

    return 0;
}
