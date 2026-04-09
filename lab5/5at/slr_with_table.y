%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex();
int yyerror(const char *s);
void print_step(const char *action, const char *stack, const char *input);
void print_table();

char stack_str[1000] = "$";
char input_str[1000];
int step_num = 0;
%}

%token ID
%start S

%%
S : E '\n'    { 
                print_step("ACCEPT", stack_str, "");
                printf("\n=== PARSING SUCCESSFUL ===\n");
                return 0; 
              }
  ;

E : E '+' T   { 
                strcat(stack_str, " E");
                print_step("Reduce E → E + T", stack_str, input_str);
              }
  | T         { 
                strcat(stack_str, " E");
                print_step("Reduce E → T", stack_str, input_str);
              }
  ;

T : T '*' F   { 
                strcat(stack_str, " T");
                print_step("Reduce T → T * F", stack_str, input_str);
              }
  | F         { 
                strcat(stack_str, " T");
                print_step("Reduce T → F", stack_str, input_str);
              }
  ;

F : '(' E ')' { 
                strcat(stack_str, " F");
                print_step("Reduce F → ( E )", stack_str, input_str);
              }
  | ID        { 
                strcat(stack_str, " F");
                print_step("Reduce F → id", stack_str, input_str);
              }
  ;

%%

void print_table() {
    printf("\n╔════════╦══════════════════════════════╦══════════════════════════════╦═══════════════════════╗\n");
    printf("║  Step  ║           Stack              ║           Input              ║        Action         ║\n");
    printf("╠════════╬══════════════════════════════╬══════════════════════════════╬═══════════════════════╣\n");
}

void print_step(const char *action, const char *stack, const char *input) {
    printf("║  %-4d  ║  %-26s  ║  %-26s  ║  %-19s  ║\n", 
           step_num++, stack, input, action);
}

int main() {
    printf("Enter expression: ");
    fgets(input_str, sizeof(input_str), stdin);
    input_str[strcspn(input_str, "\n")] = 0;
    
    printf("\n");
    print_table();
    print_step("", stack_str, input_str);
    
    FILE *temp = fmemopen(input_str, strlen(input_str), "r");
    if (temp) {
        FILE *old_stdin = stdin;
        stdin = temp;
        strcat(input_str, "\n");
        
        if (yyparse() == 0) {
            printf("╚════════╩══════════════════════════════╩══════════════════════════════╩═══════════════════════╝\n");
            stdin = old_stdin;
            fclose(temp);
            return 0;
        } else {
            printf("╚════════╩══════════════════════════════╩══════════════════════════════╩═══════════════════════╝\n");
            printf("\n=== PARSING FAILED ===\n");
            stdin = old_stdin;
            fclose(temp);
            return 1;
        }
    }
    
    if (yyparse() == 0) {
        printf("╚════════╩══════════════════════════════╩══════════════════════════════╩═══════════════════════╝\n");
        return 0;
    } else {
        printf("╚════════╩══════════════════════════════╩══════════════════════════════╩═══════════════════════╝\n");
        printf("\n=== PARSING FAILED ===\n");
        return 1;
    }
}

int yyerror(const char *s) {
    printf("║ ERROR  ║  %-26s  ║  %-26s  ║  SYNTAX ERROR         ║\n", 
           stack_str, input_str);
    printf("╚════════╩══════════════════════════════╩══════════════════════════════╩═══════════════════════╝\n");
    printf("\n=== PARSING FAILED ===\n");
    return 0;
}
