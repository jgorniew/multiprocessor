#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint16_t liczba = 0x1234;
    unsigned char *p = (unsigned char *)&liczba;

    printf("Bajt 0: %02X\n", (unsigned int)p[0]);
    printf("Bajt 1: %02X\n", (unsigned int)p[1]);

    printf("Rozmiar liczby: %u Bajtow\n", (unsigned int)sizeof(liczba));

    if (p[0] == 0x34)
    {
        printf("Architektura: little-endian\n");
    }

    if (p[0] == 0x12)
    {
        printf("Architektura: big-endian\n");
    }
}