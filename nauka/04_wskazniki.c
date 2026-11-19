#include <stdio.h>

int main(void)
{
    int x = 10;
    int *p = &x;

    printf("x = %d\n", x);
    printf("*p = %d\n", *p);

    *p = 50;

    printf("x = %d\n", x);
    printf("*p = %d\n", *p);

    return 0;
}