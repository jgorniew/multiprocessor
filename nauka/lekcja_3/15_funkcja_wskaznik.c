#include <stdio.h>

void zwieksz(int *p, int ile)
{
    *p = *p + ile;
}

int main(void)
{
    int liczba = 50;

    printf("Poczatkowa liczba: %d\n", liczba);

    zwieksz(&liczba, 5);

    printf("Po zmianie: %d\n", liczba);

    zwieksz(&liczba, 20);

    printf("Po drugiej zmianie: %d\n", liczba);
}