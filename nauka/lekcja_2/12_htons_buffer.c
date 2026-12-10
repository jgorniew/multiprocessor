#include <stdio.h>
#include <stdint.h>
#include <arpa/inet.h>
#include <string.h>

int main(void)
{
    uint16_t liczba = 0x1234;
    uint16_t sieciowa = htons(liczba);
    uint8_t buffer[2] = {0};
    uint16_t new_liczba = 0;

    printf("Wartosc poczatkowa: 0x%04X\n", (unsigned int)liczba);

    memcpy(buffer, &sieciowa, sizeof(sieciowa));

    printf("Bufor sieciowy: ");
    for (int i = 0; i < 2; i++)
    {
        printf("%02X ", (unsigned int)buffer[i]);
    }

    memcpy(&new_liczba, buffer, sizeof(buffer));
    new_liczba = ntohs(new_liczba);

    printf("\nWartosc po odczycie: 0x%04X\n", (unsigned int)new_liczba);

    return 0;
}