#include <stdio.h>

int main(void)
{
    int liczba = 50;
    int *p1 = &liczba;
    int *p2 = &liczba;

    *p1 = 100;
    
    printf("p2 = %d\n", *p2);

    *p2 = 200;
    
    printf("liczba = %d\n", liczba);

    return 0;
}