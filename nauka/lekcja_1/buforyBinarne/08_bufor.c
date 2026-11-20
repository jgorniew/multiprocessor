#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t buffer[5] = {0x01, 0x02, 0x03, 0x04, 0x05};

    for (int i = 0; i < 5; i++)
    {
        printf("%02X ", (unsigned int) buffer[i]);
    }

    printf("\n");

    buffer[2] = 0xFF;

    for (int i = 0; i < 5; i++)
    {
        printf("%02X ", (unsigned int) buffer[i]);
    }

    printf("\n");

    printf("Rozmiar bufora: %zu Bajtow\n", sizeof(buffer));
    return 0;
}