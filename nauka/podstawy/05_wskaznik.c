#include <stdio.h>

int main(void)
{
    int liczba = 100;
    int *p = &liczba;

    printf("liczba = %d\n", liczba);
    
    *p = 250;

    printf("nowa wartość liczba = %d\n", *p);

    return 0;
}