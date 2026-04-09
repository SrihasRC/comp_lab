#include <stdio.h>
#include <string.h>

int main()
{
    char v1[10], v2[10], v3[10];
    char t1[10], t2[10];

    printf("Enter first variable name and type: ");
    scanf("%s %s", v1, t1);

    printf("Enter second variable name and type: ");
    scanf("%s %s", v2, t2);

    printf("Enter result variable name: ");
    scanf("%s", v3);

    printf("\nChecking: %s op %s -> %s\n", v1, v2, v3);

    if(strcmp(t1,"int")==0 && strcmp(t2,"int")==0)
        printf("Valid operation. %s is of type int\n", v3);

    else if(strcmp(t1,"float")==0 || strcmp(t2,"float")==0)
        printf("Valid operation. %s is of type float\n", v3);

    else if(strcmp(t1,"char")==0 && strcmp(t2,"char")==0)
        printf("Valid operation. %s is of type char\n", v3);

    else
        printf("Type Error: Incompatible types\n");

    return 0;
}
