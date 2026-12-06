#ifndef MESSAGE_H
#define MESSAGE_H
#include <stdint.h>
#include <stddef.h>
// plik .h (header) informuje inne pliki, jakie typy i funkcje są dostępne

struct Message
{
    uint8_t typ;
    uint16_t id;
    uint16_t dane;
};

void encode_u16(uint8_t *buffer, uint16_t value);

uint16_t decode_u16(const uint8_t *buffer); // informuje kompilator o nazwie funkcji, argumentach i typie wyniku

void encode_message(uint8_t *buffer, const struct Message *msg);

int decode_message(struct Message *msg, const uint8_t *buffer, size_t buffer_len);
#endif