#include <stdio.h>
#include <stdint.h>

void encode_u16(uint8_t *buffer, uint16_t value)
{
    buffer[0] = (uint8_t)(value >> 8);
    buffer[1] = (uint8_t)(value & 0xFF);
}

uint16_t decode_u16(const uint8_t *buffer)
{
    return ((uint16_t)buffer[0] << 8) | buffer[1];
}

int main(void)
{
    uint16_t values[] = {0x0000, 0x0001, 0x0100, 0xFFFF, 0x1234};
    uint8_t buffer[2] = {0};

    for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++)
    {
        encode_u16(buffer, values[i]);
        printf("Sprawdzana wartosc 0x%04X, 0x%02X, 0x%02X\n", (unsigned int)values[i], (unsigned int)buffer[0], (unsigned int)buffer[1]);
        uint16_t wynik = decode_u16(buffer);
        printf("Sprawdzana wartosc 0x%04X, 0x%04X\n", (unsigned int)values[i], (unsigned int)wynik);
        if (values[i] == wynik)
        {
            printf("PASS\n");
        }else
        {
            printf("FAIL\n");
        }
    }
}