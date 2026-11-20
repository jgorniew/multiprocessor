#include <stdio.h>
#include <arpa/inet.h>

int main(void)
{
    uint16_t liczba = 0x1234;
    uint16_t sieciowa = htons(liczba);

    printf("%u\n", (unsigned int)liczba);
    printf("%u\n", (unsigned int)sieciowa);

    return 0;
}   