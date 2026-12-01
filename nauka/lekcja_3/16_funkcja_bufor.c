#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

void wyzeruj_bufor(uint8_t *buffer, size_t len)
{
    for(size_t i = 0; i < len; i++)
    {
        buffer[i] = 0;
    }
}

int main(void){
    uint8_t dane[5] = {0x10, 0x20, 0x30, 0x40, 0x50};
    
    for(size_t i = 0; i < sizeof(dane) / sizeof(dane[0]); i++)
    {
        printf("%02X ", (unsigned int)dane[i]);
    }

    wyzeruj_bufor(dane, sizeof(dane));

    printf("\n");

    for(size_t i = 0; i < sizeof(dane) / sizeof(dane[0]); i++)
    {
        printf("%02X ", (unsigned int)dane[i]);
    }

    printf("\n");

    return 0;
}