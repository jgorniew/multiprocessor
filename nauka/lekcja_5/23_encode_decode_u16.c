#include <stdio.h>
#include <stdint.h>

void encode_u16(uint8_t *buffer, uint16_t value)
{
    buffer[0] = (uint8_t)(value >> 8); // przesuniecie bitow o 8 w prawo -> 0x00AB
    buffer[1] = (uint8_t)(value & 0xFF); // pozostawia najmlodsze 8 bitow -. 0X00CD
} // (uint8_t) konwertuje wartosci 0x00AB, 0x00CD do 0xAB, 0xCD

uint16_t decode_u16(const uint8_t *buffer)
{
    uint16_t decoded = ((uint16_t)buffer[0] << 8) | buffer[1];
    return decoded;
}

int main(void)
{
    uint8_t buffer[2] = {0};
    encode_u16(buffer, 0xABCD);

    printf("0x%02X 0x%02X\n", (unsigned int)buffer[0], (unsigned int)buffer[1]);

    uint16_t wynik = decode_u16(buffer);
    printf("0x%04X\n", (unsigned int)wynik);

    return 0;
}