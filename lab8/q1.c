#include <stdio.h>
#include <string.h>

#define MAX 100

char op[MAX][5], arg1[MAX][10], arg2[MAX][10], res[MAX][10];
char uop[MAX][5], uarg1[MAX][10], uarg2[MAX][10], ures[MAX][10];
char map[MAX][10];

int n, ucount = 0;

void get_rep(char *x, char *out) {
    for (int i = 0; i < n; i++) {
        if (strcmp(res[i], x) == 0 && strlen(map[i]) > 0) {
            strcpy(out, map[i]);
            return;
        }
    }
    strcpy(out, x);
}

int find(char *o, char *a1, char *a2) {
    for (int i = 0; i < ucount; i++) {
        if (strcmp(o, uop[i]) == 0 &&
            strcmp(a1, uarg1[i]) == 0 &&
            strcmp(a2, uarg2[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    printf("Enter number of instructions: ");
    scanf("%d", &n);

    printf("Enter instructions (op arg1 arg2 result):\n");
    for (int i = 0; i < n; i++) {
        scanf("%s %s %s %s", op[i], arg1[i], arg2[i], res[i]);
        strcpy(map[i], "");
    }

    for (int i = 0; i < n; i++) {
        char a1[10], a2[10];

        get_rep(arg1[i], a1);
        get_rep(arg2[i], a2);

        int idx = find(op[i], a1, a2);

        if (idx == -1) {
            strcpy(uop[ucount], op[i]);
            strcpy(uarg1[ucount], a1);
            strcpy(uarg2[ucount], a2);
            strcpy(ures[ucount], res[i]);
            ucount++;
        } else {
            strcpy(map[i], ures[idx]);
        }
    }

    printf("\nOptimized Three Address Code:\n");
    for (int i = 0; i < ucount; i++) {
        printf("%s = %s %s %s\n",
               ures[i],
               uarg1[i],
               uop[i],
               uarg2[i]);
    }

    return 0;
}
