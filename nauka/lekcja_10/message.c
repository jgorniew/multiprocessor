#include "message.h"

void encode_u16(uint8_t *buffer, uint16_t value)
{
    buffer[0] = (uint8_t)(value >> 8);
    buffer[1] = (uint8_t)(value & 0xFF);
}

void encode_message(uint8_t *buffer, const struct Message *msg)
{
    buffer[0] = msg->typ;
    encode_u16(&buffer[1], msg->id);
    encode_u16(&buffer[3], msg->dane);
}

uint16_t decode_u16(const uint8_t *buffer)
{
    return ((uint16_t)buffer[0] << 8 | buffer[1]);
}

int decode_message(struct Message *msg, const uint8_t *buffer, size_t buffer_len)
{
    if (buffer_len != 5)
    {
        return -1;
    }
    msg->typ = buffer[0];
    msg->id = decode_u16(&buffer[1]);
    msg->dane = decode_u16(&buffer[3]);

    return 0;
}