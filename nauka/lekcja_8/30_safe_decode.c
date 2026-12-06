#include <stdio.h>
#include <stdint.h>

struct Message
{
    uint8_t typ;
    uint16_t id;
    uint16_t dane;
};

uint16_t decode_u16(const uint8_t *buffer)
{
    return ((uint16_t)buffer[0] << 8 | buffer[1]);
}

int decode_message(struct Message *msg, const uint8_t *buffer, size_t buffer_len)
{
    if (buffer_len >= 5)
    {
        msg->typ = buffer[0];
        msg->id = decode_u16(&buffer[1]);
        msg->dane = decode_u16(&buffer[3]);

        return 0;
    }else
    {
        return -1;   
    }
}

int main(void)
{
    struct Message msg = {0};

    uint8_t buffer[] = {0x01, 0x12, 0x34, 0xAB, 0xCD};
    
    int result = decode_message(&msg, buffer, sizeof(buffer));
    if (result != 0)
    {   
        printf("ODRZUCONO\n");
        return 1;
    }else
    {
        printf("Typ: 0x%02X\n", (unsigned int)msg.typ);
        printf("ID: 0x%04X\n", (unsigned int)msg.id);
        printf("Dane 0x%04X\n", (unsigned int)msg.dane);

        return 0;
    }
    
}