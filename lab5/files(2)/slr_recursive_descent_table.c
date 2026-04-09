#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char input[100];
char input_display[100];
int pos = 0;
int step = 0;
char stack_display[500] = "$";

void print_table_header() {
    printf("\n╔════════╦══════════════════════════════╦══════════════════════════════╦═══════════════════════╗\n");
    printf("║  Step  ║           Stack              ║           Input              ║        Action         ║\n");
    printf("╠════════╬══════════════════════════════╬══════════════════════════════╬═══════════════════════╣\n");
}

void print_step(const char* action) {
    char remaining[100];
    sprintf(remaining, "%s$", &input[pos]);
    printf("║  %-4d  ║  %-26s  ║  %-26s  ║  %-19s  ║\n", 
           step++, stack_display, remaining, action);
}

char* get_token() {
    while (input[pos] == ' ' || input[pos] == '\t') pos++;
    
    static char token[10];
    if (input[pos] == '\0') {
        strcpy(token, "$");
        return token;
    }
    
    if (strncmp(&input[pos], "id", 2) == 0) {
        strcpy(token, "id");
        pos += 2;
        return token;
    }
    
    token[0] = input[pos++];
    token[1] = '\0';
    return token;
}

int E(), T(), F();

int F() {
    char* tok = get_token();
    
    if (strcmp(tok, "(") == 0) {
        strcat(stack_display, " (");
        print_step("Shift (");
        
        if (!E()) return 0;
        
        tok = get_token();
        if (strcmp(tok, ")") != 0) return 0;
        
        strcat(stack_display, " )");
        print_step("Shift )");
        print_step("Reduce F → ( E )");
        return 1;
    } else if (strcmp(tok, "id") == 0) {
        strcat(stack_display, " id");
        print_step("Shift id");
        print_step("Reduce F → id");
        return 1;
    }
    
    pos -= strlen(tok);
    return 0;
}

int T() {
    if (!F()) return 0;
    print_step("Reduce T → F");
    
    while (1) {
        int save_pos = pos;
        char* tok = get_token();
        
        if (strcmp(tok, "*") == 0) {
            strcat(stack_display, " *");
            print_step("Shift *");
            
            if (!F()) return 0;
            print_step("Reduce T → T * F");
        } else {
            pos = save_pos;
            break;
        }
    }
    
    return 1;
}

int E() {
    if (!T()) return 0;
    print_step("Reduce E → T");
    
    while (1) {
        int save_pos = pos;
        char* tok = get_token();
        
        if (strcmp(tok, "+") == 0) {
            strcat(stack_display, " +");
            print_step("Shift +");
            
            if (!T()) return 0;
            print_step("Reduce E → E + T");
        } else {
            pos = save_pos;
            break;
        }
    }
    
    return 1;
}

int main() {
    printf("Enter expression: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
    strcpy(input_display, input);
    
    pos = 0;
    step = 0;
    
    print_table_header();
    print_step("Initial");
    
    if (E()) {
        char* tok = get_token();
        if (strcmp(tok, "$") == 0) {
            print_step("Reduce S → E");
            print_step("ACCEPT");
            printf("╚════════╩══════════════════════════════╩══════════════════════════════╩═══════════════════════╝\n");
            printf("\n=== PARSING SUCCESSFUL ===\n");
            return 0;
        }
    }
    
    print_step("SYNTAX ERROR");
    printf("╚════════╩══════════════════════════════╩══════════════════════════════════╩═══════════════════════╝\n");
    printf("\n=== PARSING FAILED ===\n");
    return 1;
}
