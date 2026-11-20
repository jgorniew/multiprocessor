#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main(void)
{
    uint8_t source[5] = {0x10, 0x20, 0x30, 0x40, 0x50};
    uint8_t destination[5] = {0};

    for(int i = 0; i < 5; i++)
    {
        printf("%02X ", (unsigned int)source[i]);
    }

    printf("\n");

    for(int i = 0; i < 5; i++)
    {
        printf("%02X ", (unsigned int)destination[i]);
    }

    printf("\n");

    memcpy(destination, source, sizeof(source));
    destination[2] = 0xFF;

    memset(source, 0, sizeof(source));

    for(int i = 0; i < 5; i++)
    {
        printf("%02X ", (unsigned int)source[i]);
    }
    
    printf("\n");

    for(int i = 0; i < 5; i++)
    {
        printf("%02X ", (unsigned int)destination[i]);
    }
    
    printf("\n");

    return 0;
}