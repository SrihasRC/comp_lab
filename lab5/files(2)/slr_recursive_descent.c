#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char input[100];
int pos = 0;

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
        printf("Reduce F → ( E )\n");
        if (!E()) return 0;
        tok = get_token();
        if (strcmp(tok, ")") != 0) return 0;
        return 1;
    } else if (strcmp(tok, "id") == 0) {
        printf("Reduce F → id\n");
        return 1;
    }
    
    pos -= strlen(tok);
    return 0;
}

int T() {
    if (!F()) return 0;
    printf("Reduce T → F\n");
    
    while (1) {
        int save_pos = pos;
        char* tok = get_token();
        
        if (strcmp(tok, "*") == 0) {
            if (!F()) return 0;
            printf("Reduce T → T * F\n");
        } else {
            pos = save_pos;
            break;
        }
    }
    
    return 1;
}

int E() {
    if (!T()) return 0;
    printf("Reduce E → T\n");
    
    while (1) {
        int save_pos = pos;
        char* tok = get_token();
        
        if (strcmp(tok, "+") == 0) {
            if (!T()) return 0;
            printf("Reduce E → E + T\n");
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
    
    pos = 0;
    
    if (E()) {
        char* tok = get_token();
        if (strcmp(tok, "$") == 0) {
            printf("Reduce S → E\n");
            printf("ACCEPT\n");
            return 0;
        }
    }
    
    printf("SYNTAX ERROR\n");
    printf("REJECT\n");
    return 1;
}
