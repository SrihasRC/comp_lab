#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STACK 100
#define MAX_INPUT 100

typedef struct {
    int state;
    char symbol;
} StackItem;

StackItem stack[MAX_STACK];
int stack_top = 0;
char input[MAX_INPUT];
int input_pos = 0;

int action_table[12][6] = {
    {0, 0, 5, 0, 2, 0},       // State 0: shift on ( and id
    {0, 0, 5, 0, 2, 0},       // State 1
    {-5, -5, -5, -5, -5, -5}, // State 2: reduce F->id
    {7, 0, 0, 0, 0, 0},       // State 3: shift on +
    {0, 8, 0, 0, 0, 0},       // State 4: shift on *
    {-1, -1, -1, -1, -1, -1}, // State 5: reduce T->F
    {7, 0, 0, 9, 0, 0},       // State 6: shift on + or )
    {0, 0, 5, 0, 2, 0},       // State 7
    {0, 0, 5, 0, 2, 0},       // State 8
    {-4, -4, -4, -4, -4, -4}, // State 9: reduce F->(E)
    {0, 8, 0, 0, 0, 999},     // State 10: shift * or accept
    {-2, -2, -2, -2, -2, -2}  // State 11: reduce T->T*F
};

int goto_table[12][3] = {
    {3, 4, 5},   // State 0
    {6, 4, 5},   // State 1
    {0, 0, 0},   // State 2
    {0, 0, 0},   // State 3
    {0, 0, 0},   // State 4
    {0, 0, 0},   // State 5
    {0, 0, 0},   // State 6
    {0, 10, 5},  // State 7
    {0, 0, 11},  // State 8
    {0, 0, 0},   // State 9
    {0, 0, 0},   // State 10
    {0, 0, 0}    // State 11
};

char* productions[] = {
    "E -> E + T",
    "E -> T",
    "T -> T * F",
    "T -> F",
    "F -> ( E )",
    "F -> id"
};

int prod_length[] = {3, 1, 3, 1, 3, 1};
char prod_lhs[] = {'E', 'E', 'T', 'T', 'F', 'F'};

void push(int state, char symbol) {
    stack[++stack_top].state = state;
    stack[stack_top].symbol = symbol;
}

void pop(int n) {
    stack_top -= n;
}

int get_terminal_index(char c) {
    if (c == '+') return 0;
    if (c == '*') return 1;
    if (c == '(') return 2;
    if (c == ')') return 3;
    if (strncmp(&input[input_pos], "id", 2) == 0) return 4;
    if (c == '$') return 5;
    return -1;
}

int get_nonterminal_index(char c) {
    if (c == 'E') return 0;
    if (c == 'T') return 1;
    if (c == 'F') return 2;
    return -1;
}

char get_next_token() {
    while (input[input_pos] == ' ' || input[input_pos] == '\t') input_pos++;
    
    if (input[input_pos] == '\0') return '$';
    if (strncmp(&input[input_pos], "id", 2) == 0) {
        input_pos += 2;
        return 'i';
    }
    return input[input_pos++];
}

void parse() {
    stack_top = 0;
    push(0, '$');
    
    char lookahead = get_next_token();
    
    while (1) {
        int state = stack[stack_top].state;
        int term_idx = get_terminal_index(lookahead);
        
        if (term_idx == -1) {
            printf("SYNTAX ERROR\n");
            printf("REJECT\n");
            return;
        }
        
        int action = action_table[state][term_idx];
        
        if (action == 999) {
            printf("Reduce S → E\n");
            printf("ACCEPT\n");
            return;
        }
        
        if (action > 0) {
            push(action, lookahead);
            lookahead = get_next_token();
        } else if (action < 0) {
            int prod_num = -action - 1;
            
            printf("Reduce %s\n", productions[prod_num]);
            
            pop(prod_length[prod_num]);
            
            int goto_state = goto_table[stack[stack_top].state][get_nonterminal_index(prod_lhs[prod_num])];
            push(goto_state, prod_lhs[prod_num]);
        } else {
            printf("SYNTAX ERROR\n");
            printf("REJECT\n");
            return;
        }
    }
}

int main() {
    printf("Enter expression: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
    
    input_pos = 0;
    parse();
    
    return 0;
}