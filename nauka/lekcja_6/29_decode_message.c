#include <stdio.h>
#include <stdint.h>

struct Message
{
    uint8_t typ;
    uint16_t id;
    uint16_t dane;
};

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
    return ((uint16_t)buffer[0] << 8) | buffer[1];
}

void decode_message(struct Message *msg, const uint8_t *buffer)
{
    msg->typ = buffer[0];
    msg->id = decode_u16(&buffer[1]);
    msg->dane = decode_u16(&buffer[3]);
}

int main(void)
{
    struct Message msg = 
    {
        .typ = 0x01, 
        .id = 0x1234, 
        .dane = 0xABCD
    };

    struct Message msg1 = {0};  
    
    uint8_t buffer[5] = {0};
    encode_message(buffer, &msg);

    for (size_t i = 0; i < sizeof(buffer); i++)
    {
        printf("0x%02X ", (unsigned int)buffer[i]);
    }
    printf("\n");

    decode_message(&msg1, buffer);
    printf("Typ: 0x%02X\n", (unsigned int)msg1.typ);
    printf("ID: 0x%04X\n", (unsigned int)msg1.id);
    printf("Dane 0x%04X\n", (unsigned int)msg1.dane);

    return 0;
}