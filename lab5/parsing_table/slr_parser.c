#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROD 50
#define MAX_SYMBOLS 20
#define MAX_STATES 100
#define MAX_ITEMS 200

typedef struct {
    char lhs;
    char rhs[MAX_SYMBOLS];
} Production;

typedef struct {
    int prod_num;
    int dot_pos;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int item_count;
} State;

Production productions[MAX_PROD];
int prod_count = 0;
char terminals[MAX_SYMBOLS];
char nonterminals[MAX_SYMBOLS];
int term_count = 0, nonterm_count = 0;

State states[MAX_STATES];
int state_count = 0;

int action[MAX_STATES][MAX_SYMBOLS];
int go_to[MAX_STATES][MAX_SYMBOLS];

char first[MAX_SYMBOLS][MAX_SYMBOLS];
char follow[MAX_SYMBOLS][MAX_SYMBOLS];

int is_terminal(char c) {
    for (int i = 0; i < term_count; i++)
        if (terminals[i] == c) return 1;
    return 0;
}

int is_nonterminal(char c) {
    for (int i = 0; i < nonterm_count; i++)
        if (nonterminals[i] == c) return 1;
    return 0;
}

void add_symbol(char c) {
    if (isupper(c)) {
        for (int i = 0; i < nonterm_count; i++)
            if (nonterminals[i] == c) return;
        nonterminals[nonterm_count++] = c;
    } else {
        for (int i = 0; i < term_count; i++)
            if (terminals[i] == c) return;
        terminals[term_count++] = c;
    }
}

void read_grammar(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Error opening file\n");
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), fp)) {
        if (strlen(line) < 3) continue;
        
        char lhs = line[0];
        add_symbol(lhs);
        
        char *rhs = strchr(line, '>');
        if (!rhs) continue;
        rhs += 1;
        
        while (*rhs == ' ') rhs++;
        
        char prod_rhs[MAX_SYMBOLS];
        int idx = 0;
        
        for (int i = 0; rhs[i] && rhs[i] != '\n' && rhs[i] != '|'; i++) {
            if (rhs[i] != ' ') {
                prod_rhs[idx++] = rhs[i];
                add_symbol(rhs[i]);
            }
        }
        prod_rhs[idx] = '\0';
        
        productions[prod_count].lhs = lhs;
        strcpy(productions[prod_count].rhs, prod_rhs);
        prod_count++;
    }
    
    fclose(fp);
    
    add_symbol('$');
}

void compute_first() {
    for (int i = 0; i < MAX_SYMBOLS; i++)
        for (int j = 0; j < MAX_SYMBOLS; j++)
            first[i][j] = 0;
    
    for (int i = 0; i < term_count; i++)
        first[terminals[i]][terminals[i]] = 1;
    
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int i = 0; i < prod_count; i++) {
            char A = productions[i].lhs;
            char *rhs = productions[i].rhs;
            
            if (strlen(rhs) == 0 || strcmp(rhs, "e") == 0) {
                if (!first[A]['e']) {
                    first[A]['e'] = 1;
                    changed = 1;
                }
            } else {
                for (int j = 0; j < strlen(rhs); j++) {
                    char B = rhs[j];
                    
                    for (int k = 0; k < MAX_SYMBOLS; k++) {
                        if (first[B][k] && k != 'e' && !first[A][k]) {
                            first[A][k] = 1;
                            changed = 1;
                        }
                    }
                    
                    if (!first[B]['e']) break;
                    
                    if (j == strlen(rhs) - 1 && !first[A]['e']) {
                        first[A]['e'] = 1;
                        changed = 1;
                    }
                }
            }
        }
    }
}

void compute_follow() {
    for (int i = 0; i < MAX_SYMBOLS; i++)
        for (int j = 0; j < MAX_SYMBOLS; j++)
            follow[i][j] = 0;
    
    follow[productions[0].lhs]['$'] = 1;
    
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int i = 0; i < prod_count; i++) {
            char A = productions[i].lhs;
            char *rhs = productions[i].rhs;
            
            for (int j = 0; j < strlen(rhs); j++) {
                char B = rhs[j];
                if (!is_nonterminal(B)) continue;
                
                if (j == strlen(rhs) - 1) {
                    for (int k = 0; k < MAX_SYMBOLS; k++) {
                        if (follow[A][k] && !follow[B][k]) {
                            follow[B][k] = 1;
                            changed = 1;
                        }
                    }
                } else {
                    int all_epsilon = 1;
                    for (int k = j + 1; k < strlen(rhs); k++) {
                        char C = rhs[k];
                        
                        for (int m = 0; m < MAX_SYMBOLS; m++) {
                            if (first[C][m] && m != 'e' && !follow[B][m]) {
                                follow[B][m] = 1;
                                changed = 1;
                            }
                        }
                        
                        if (!first[C]['e']) {
                            all_epsilon = 0;
                            break;
                        }
                    }
                    
                    if (all_epsilon) {
                        for (int k = 0; k < MAX_SYMBOLS; k++) {
                            if (follow[A][k] && !follow[B][k]) {
                                follow[B][k] = 1;
                                changed = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}

void closure(State *state) {
    int added = 1;
    while (added) {
        added = 0;
        for (int i = 0; i < state->item_count; i++) {
            Item item = state->items[i];
            char *rhs = productions[item.prod_num].rhs;
            
            if (item.dot_pos >= strlen(rhs)) continue;
            
            char next = rhs[item.dot_pos];
            if (!is_nonterminal(next)) continue;
            
            for (int j = 0; j < prod_count; j++) {
                if (productions[j].lhs == next) {
                    int exists = 0;
                    for (int k = 0; k < state->item_count; k++) {
                        if (state->items[k].prod_num == j && state->items[k].dot_pos == 0) {
                            exists = 1;
                            break;
                        }
                    }
                    
                    if (!exists) {
                        state->items[state->item_count].prod_num = j;
                        state->items[state->item_count].dot_pos = 0;
                        state->item_count++;
                        added = 1;
                    }
                }
            }
        }
    }
}

int states_equal(State *s1, State *s2) {
    if (s1->item_count != s2->item_count) return 0;
    
    for (int i = 0; i < s1->item_count; i++) {
        int found = 0;
        for (int j = 0; j < s2->item_count; j++) {
            if (s1->items[i].prod_num == s2->items[j].prod_num &&
                s1->items[i].dot_pos == s2->items[j].dot_pos) {
                found = 1;
                break;
            }
        }
        if (!found) return 0;
    }
    return 1;
}

State compute_goto(State *state, char symbol) {
    State new_state;
    new_state.item_count = 0;
    
    for (int i = 0; i < state->item_count; i++) {
        Item item = state->items[i];
        char *rhs = productions[item.prod_num].rhs;
        
        if (item.dot_pos < strlen(rhs) && rhs[item.dot_pos] == symbol) {
            new_state.items[new_state.item_count].prod_num = item.prod_num;
            new_state.items[new_state.item_count].dot_pos = item.dot_pos + 1;
            new_state.item_count++;
        }
    }
    
    closure(&new_state);
    return new_state;
}

void build_states() {
    states[0].items[0].prod_num = 0;
    states[0].items[0].dot_pos = 0;
    states[0].item_count = 1;
    closure(&states[0]);
    state_count = 1;
    
    for (int i = 0; i < state_count; i++) {
        for (int j = 0; j < term_count; j++) {
            State new_state = compute_goto(&states[i], terminals[j]);
            if (new_state.item_count == 0) continue;
            
            int exists = -1;
            for (int k = 0; k < state_count; k++) {
                if (states_equal(&new_state, &states[k])) {
                    exists = k;
                    break;
                }
            }
            
            if (exists == -1) {
                states[state_count] = new_state;
                action[i][terminals[j]] = state_count;
                state_count++;
            } else {
                action[i][terminals[j]] = exists;
            }
        }
        
        for (int j = 0; j < nonterm_count; j++) {
            State new_state = compute_goto(&states[i], nonterminals[j]);
            if (new_state.item_count == 0) continue;
            
            int exists = -1;
            for (int k = 0; k < state_count; k++) {
                if (states_equal(&new_state, &states[k])) {
                    exists = k;
                    break;
                }
            }
            
            if (exists == -1) {
                states[state_count] = new_state;
                go_to[i][nonterminals[j]] = state_count;
                state_count++;
            } else {
                go_to[i][nonterminals[j]] = exists;
            }
        }
    }
}

void build_parsing_table() {
    for (int i = 0; i < MAX_STATES; i++)
        for (int j = 0; j < MAX_SYMBOLS; j++)
            action[i][j] = -1;
    
    build_states();
    
    for (int i = 0; i < state_count; i++) {
        for (int j = 0; j < states[i].item_count; j++) {
            Item item = states[i].items[j];
            char *rhs = productions[item.prod_num].rhs;
            
            if (item.dot_pos < strlen(rhs)) {
                char next = rhs[item.dot_pos];
                if (is_terminal(next) && action[i][next] == -1) {
                    action[i][next] = 1000 + action[i][next] + 1000;
                }
            } else {
                if (item.prod_num == 0) {
                    action[i]['$'] = 9999;
                } else {
                    for (int k = 0; k < MAX_SYMBOLS; k++) {
                        if (follow[productions[item.prod_num].lhs][k]) {
                            action[i][k] = -2000 - item.prod_num;
                        }
                    }
                }
            }
        }
    }
}

void print_parsing_table() {
    printf("\nSLR Parsing Table:\n");
    printf("=================\n\n");
    
    printf("Productions:\n");
    for (int i = 0; i < prod_count; i++) {
        printf("%d: %c -> %s\n", i, productions[i].lhs, 
               strlen(productions[i].rhs) == 0 ? "ε" : productions[i].rhs);
    }
    
    printf("\nStates:\n");
    for (int i = 0; i < state_count; i++) {
        printf("State %d:\n", i);
        for (int j = 0; j < states[i].item_count; j++) {
            Item item = states[i].items[j];
            printf("  %c -> ", productions[item.prod_num].lhs);
            char *rhs = productions[item.prod_num].rhs;
            for (int k = 0; k < strlen(rhs); k++) {
                if (k == item.dot_pos) printf(".");
                printf("%c", rhs[k]);
            }
            if (item.dot_pos >= strlen(rhs)) printf(".");
            printf("\n");
        }
        printf("\n");
    }
    
    printf("\nAction and Goto Table:\n");
    printf("State\t");
    for (int i = 0; i < term_count; i++)
        printf("%c\t", terminals[i]);
    for (int i = 0; i < nonterm_count; i++)
        printf("%c\t", nonterminals[i]);
    printf("\n");
    
    for (int i = 0; i < state_count; i++) {
        printf("%d\t", i);
        for (int j = 0; j < term_count; j++) {
            int val = action[i][terminals[j]];
            if (val == -1) printf("\t");
            else if (val == 9999) printf("acc\t");
            else if (val < -1000) printf("r%d\t", -(val + 2000));
            else if (val >= 0) printf("s%d\t", val);
        }
        for (int j = 0; j < nonterm_count; j++) {
            int val = go_to[i][nonterminals[j]];
            if (val > 0) printf("%d\t", val);
            else printf("\t");
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <grammar_file>\n", argv[0]);
        return 1;
    }
    
    read_grammar(argv[1]);
    compute_first();
    compute_follow();
    build_parsing_table();
    print_parsing_table();
    
    return 0;
}
