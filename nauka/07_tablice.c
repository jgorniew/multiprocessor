#include <stdio.h>
#include <stdint.h>

int main(void)
{
    int liczby[5] = {10, 20, 30, 40, 50};

    printf("Pierwszy: %d\n", liczby[0]);
    printf("Drugi: %d\n", liczby[1]);
    printf("Trzeci: %d\n", liczby[2]);

    int *p = &liczby[0];
    *(p+1) = 99;

    printf("Drugi po zmianie: %d\n", liczby[1]);
    printf("Rozmiar tablicy: %zu \n Bajtów", sizeof(liczby));

    return 0;
}