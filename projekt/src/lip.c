#include "lip.h"
#include <string.h> // memcpy()

static void encode_u16(uint8_t *buffer, uint16_t value)
{
    buffer[0] = (uint8_t)(value >> 8);
    buffer[1] = (uint8_t)(value & 0xFF);
}

static uint16_t decode_u16(const uint8_t *buffer)
{
    return ((uint16_t)buffer[0] << 8 | buffer[1]);
}

int lip_encode (uint8_t *buffer, size_t buffer_capacity, const lip_header_t *header, const uint8_t *payload, size_t *written_len)
{
    if (buffer == NULL)
    {
        return -1;
    }

    if (header == NULL)
    {
        return -1;
    }

    if (written_len == NULL)
    {
        return -1;
    }

    if (payload == NULL && header->payload_len > 0)
    {
        return -1;
    }

    if (buffer_capacity < LIP_HEADER_SIZE)
    {
        return -1;
    }

    if (header->payload_len > buffer_capacity - LIP_HEADER_SIZE)
    {
        return -1;
    }

    encode_u16(&buffer[0], header->magic);
    buffer[2] = header->version;
    buffer[3] = header->type;
    buffer[4] = header->flags;
    buffer[5] = header->logical_port;
    encode_u16(&buffer[6], header->node_id);
    encode_u16(&buffer[8], header->seq);
    encode_u16(&buffer[10], header->payload_len);

    if (header->payload_len > 0)
    {
        memcpy(&buffer[LIP_HEADER_SIZE], payload, header->payload_len);
    }
    
    *written_len = LIP_HEADER_SIZE + header->payload_len;

    return 0;
}
int lip_decode(const uint8_t *buffer, size_t buffer_len, lip_header_t *header, const uint8_t **payload)
{
    if (buffer == NULL)
    {
        return -1;
    }

    if (buffer_len < LIP_HEADER_SIZE)
    {
        return -1;
    }

    if (header == NULL)
    {
        return -1;
    }

    if (payload == NULL)
    {
        return -1;
    }

    header->magic = decode_u16(&buffer[0]);
    header->version = buffer[2];
    header->type = buffer[3];
    header->flags = buffer[4];
    header->logical_port = buffer[5];
    header->node_id = decode_u16(&buffer[6]);
    header->seq = decode_u16(&buffer[8]);
    header->payload_len = decode_u16(&buffer[10]);

    if (header->payload_len != buffer_len - LIP_HEADER_SIZE)
    {
        return -1;
    }

    if (header->magic != LIP_MAGIC)
    {
        return -1;
    }

    if ((header->version != LIP_VERSION))
    {
        return -1;
    }

    switch (buffer[3])
    {
        case LIP_TYPE_RESERVED:
        return -1;

        case LIP_TYPE_REGISTER:
        case LIP_TYPE_CONFIG:
        case LIP_TYPE_DATA:
        case LIP_TYPE_ACK:
        case LIP_TYPE_DIAG:
        case LIP_TYPE_ERROR:
        break;

        default:
        return -1;
    }

    if ((header->flags & (uint8_t)(~LIP_ALLOWED_FLAGS)) != 0)
    {
        return -1;
    }

    if ((header->flags & LIP_FLAG_RETX) && (header->flags & LIP_FLAG_ACK_REQ) == 0)
    {
        return -1;
    }

    if ((header->type == LIP_TYPE_ACK) && ((header->flags != 0x00) || (header->payload_len != 0)))
    {
        return -1;
    }

    if (((header->type == LIP_TYPE_REGISTER) || (header->type == LIP_TYPE_ERROR)) && (header->payload_len != 1))
    {
        return -1;
    }

    if ((header->type == LIP_TYPE_DIAG) && (header->payload_len < 1))
    {
        return -1;
    }

    if (((header->type == LIP_TYPE_DATA) || (header->type == LIP_TYPE_REGISTER) || (header->type == LIP_TYPE_CONFIG)) && ((header->flags & LIP_FLAG_ACK_REQ) == 0))
    {
        return -1;
    }

    if (((header->type == LIP_TYPE_ERROR) || (header->type == LIP_TYPE_DIAG)) && ((header->flags & LIP_FLAG_ACK_REQ) != 0))
    {
        return -1;
    }

    *payload = &buffer[LIP_HEADER_SIZE];
    
    return 0;
}