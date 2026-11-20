#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main(void)
{
    uint8_t source[6] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60};
    uint8_t packet[8] = {0};

    memcpy(packet+2, source + 1, 4);
    packet[5] = 0xFF;

    uint8_t *p = packet;
    *(p+1) = 0xAA;

    memset(source, 0, 2);

    printf("SOURCE:\n");
    for(int i = 0; i < 6; i++)
    {
        printf("%02X ", (unsigned int)source[i]);
    }

    printf("\n");

    printf("PACKET:\n");
    for(int i = 0; i < 8; i++)
    {
        printf("%02X ", (unsigned int)packet[i]);
    }
    printf("\n");

    printf("Rozmiar SOURCE: %zu Bajtow\n", sizeof(source));
    printf("Rozmiar PACKET: %zu Bajtow\n", sizeof(packet));
}