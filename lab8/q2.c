#include <stdio.h>
#include <string.h>

#define MAX 100

struct Node {
    char op[5];
    int left;
    int right;
    char label[10];
};

struct Node nodes[MAX];
int count = 0;

char var[MAX][10];
int var_node[MAX];
int var_count = 0;

int get_var_node(char *v) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(var[i], v) == 0)
            return var_node[i];
    }
    return -1;
}

void set_var_node(char *v, int node) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(var[i], v) == 0) {
            var_node[i] = node;
            return;
        }
    }
    strcpy(var[var_count], v);
    var_node[var_count++] = node;
}

int make_leaf(char *val) {
    int idx = get_var_node(val);
    if (idx != -1) return idx;

    strcpy(nodes[count].op, "");
    strcpy(nodes[count].label, val);
    nodes[count].left = -1;
    nodes[count].right = -1;

    set_var_node(val, count);
    return count++;
}

int find_node(char *op, int l, int r) {
    for (int i = 0; i < count; i++) {
        if (strcmp(nodes[i].op, op) == 0 &&
            nodes[i].left == l &&
            nodes[i].right == r)
            return i;
    }
    return -1;
}

int make_node(char *op, int l, int r) {
    int idx = find_node(op, l, r);
    if (idx != -1) return idx;

    strcpy(nodes[count].op, op);
    strcpy(nodes[count].label, "");
    nodes[count].left = l;
    nodes[count].right = r;

    return count++;
}

int main() {
    int n;
    printf("Enter number of statements: ");
    scanf("%d", &n);

    char res[10], op[5], a[10], b[10];

    printf("Enter statements (result op arg1 arg2):\n");
    for (int i = 0; i < n; i++) {
        scanf("%s %s %s %s", res, op, a, b);

        int l = get_var_node(a);
        if (l == -1) l = make_leaf(a);

        int r = get_var_node(b);
        if (r == -1) r = make_leaf(b);

        int node = make_node(op, l, r);

        set_var_node(res, node);
        strcpy(nodes[node].label, res);
    }

    printf("\nDAG Representation:\n");
    for (int i = 0; i < count; i++) {
        if (nodes[i].left == -1) {
            printf("%d : %s\n", i, nodes[i].label);
        } else {
            printf("%d : %d %s %d -> %s\n",
                   i,
                   nodes[i].left,
                   nodes[i].op,
                   nodes[i].right,
                   nodes[i].label);
        }
    }

    return 0;
}
