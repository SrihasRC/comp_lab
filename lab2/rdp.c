#include <stdio.h>
#include <stdlib.h>

char input[100];
int pos = 0;

void E();
void Eprime();
void T();
void Tprime();
void F();

void error() {
    printf("Syntax Error\n");
    exit(1);
}

void match(char expected) {
    if (input[pos] == expected)
        pos++;
    else
        error();
}

void E() {
    T();
    Eprime();
}

void Eprime() {
    if (input[pos] == '+') {
        match('+');
        T();
        Eprime();
    }
}

void T() {
    F();
    Tprime();
}

void Tprime() {
    if (input[pos] == '*') {
        match('*');
        F();
        Tprime();
    }
}

void F() {
    if (input[pos] == '(') {
        match('(');
        E();
        match(')');
    }
    else if (input[pos] == 'i') {
        match('i');
    }
    else {
        error();
    }
}

int main() {
    printf("Enter expression (use i for id): ");
    scanf("%s", input);

    E();

    if (input[pos] == '\0')
        printf("Valid Syntax\n");
    else
        printf("Syntax Error\n");

    return 0;
}
