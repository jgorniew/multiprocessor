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
    uint8_t typ = 0x01;
    uint16_t id = 0x1234;
    uint16_t dane = 0xABCD;

    uint8_t buffer[5] = {0};

    buffer[0] = typ;

    encode_u16(&buffer[1], id);

    encode_u16(&buffer[3], dane);

    for (size_t i = 0; i < sizeof(buffer); i++)
    {
        printf("%02X ", (unsigned int)buffer[i]);
    }

    printf("\n");

    uint8_t odczytany_typ = buffer[0];
    uint16_t odczytane_id = decode_u16(&buffer[1]);
    uint16_t odczytane_dane = decode_u16(&buffer[3]);

    printf("Typ: 0x%02X\n", (unsigned int)odczytany_typ);
    printf("ID: 0x%04X\n", (unsigned int)odczytane_id);
    printf("Dane: 0x%04X\n", (unsigned int)odczytane_dane);
    return 0;
}