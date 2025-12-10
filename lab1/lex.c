#include <stdio.h>
#include <ctype.h>
#include <string.h>

char keywords[][20] = {
    "int", "float", "char", "double", "long",
    "short", "void", "return", "if", "else",
    "for", "while", "do", "switch", "case", "break"
};

int isKeyword(char *str) {
    for (int i = 0; i < 16; i++) {
        if (strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

// ---------- SYMBOL TABLE ----------
char symbolTable[100][50];
int symbolCount = 0;

void addSymbol(char *str) {
    for (int i = 0; i < symbolCount; i++) {
        if (strcmp(symbolTable[i], str) == 0)
            return; // already exists
    }
    strcpy(symbolTable[symbolCount++], str);
}

// ---------- MAIN LEXICAL ANALYZER ----------
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <inputfile>\n", argv[0]);
        return 1;
    }

    FILE *fp;
    char ch, buffer[50];
    int i = 0;

    fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Cannot open file: %s\n", argv[1]);
        return 1;
    }

    printf("TOKENS:\n");

    while ((ch = fgetc(fp)) != EOF) {

        // ---------- IDENTIFIERS / KEYWORDS ----------
        if (isalpha(ch) || ch == '_') {
            buffer[i++] = ch;

            while ((ch = fgetc(fp)) != EOF && (isalnum(ch) || ch == '_')) {
                buffer[i++] = ch;
            }

            buffer[i] = '\0';
            i = 0;

            if (isKeyword(buffer)) {
                printf("<KEYWORD, %s>\n", buffer);
            } else {
                printf("<IDENTIFIER, %s>\n", buffer);
                addSymbol(buffer);
            }

            ungetc(ch, fp); // put back char
        }

        // ---------- NUMERIC CONSTANT ----------
        else if (isdigit(ch)) {
            buffer[i++] = ch;

            while ((ch = fgetc(fp)) != EOF && isdigit(ch)) {
                buffer[i++] = ch;
            }

            buffer[i] = '\0';
            i = 0;

            printf("<NUMBER, %s>\n", buffer);
            ungetc(ch, fp);
        }

        // ---------- OPERATORS ----------
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' ||
                 ch == '=' || ch == '<' || ch == '>') {

            char next = fgetc(fp);

            if ((ch == '=' && next == '=') ||
                (ch == '<' && next == '=') ||
                (ch == '>' && next == '=')) {

                printf("<OPERATOR, %c%c>\n", ch, next);
            } else {
                printf("<OPERATOR, %c>\n", ch);
                ungetc(next, fp);
            }
        }

        // ---------- SEPARATORS ----------
        else if (ch == ';' || ch == ',' || ch == '(' || ch == ')' ||
                 ch == '{' || ch == '}' || ch == '[' || ch == ']') {

            printf("<SEPARATOR, %c>\n", ch);
        }

        // ---------- IGNORE WHITESPACE ----------
        else if (ch == ' ' || ch == '\n' || ch == '\t') {
            continue;
        }

        // ---------- UNKNOWN ----------
        else {
            printf("<UNKNOWN, %c>\n", ch);
        }
    }

    fclose(fp);

    // ---------- PRINT SYMBOL TABLE ----------
    printf("\nSYMBOL TABLE:\n");
    for (int j = 0; j < symbolCount; j++) {
        printf("%d  %s\n", j + 1, symbolTable[j]);
    }

    return 0;
}

