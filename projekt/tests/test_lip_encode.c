
#include "lip.h"
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    lip_header_t header = {
        .magic = LIP_MAGIC,
        .version = LIP_VERSION,
        .type = LIP_TYPE_DATA,
        .flags = LIP_FLAG_ACK_REQ,
        .logical_port = 2,
        .node_id = 7,
        .seq = 42,
        .payload_len = 3
    };

    uint8_t payload[3] = {0xAA, 0xBB, 0xCC};
    uint8_t buffer[128] = {0};
    size_t written_len = 0;

    int result = lip_encode(
        buffer,
        sizeof(buffer),
        &header,
        payload,
        &written_len
    );

    if (result != 0)
    {
        printf("Blad kodowania LIP\n");
        return 1;
    }

    printf("written_len = %zu\n", written_len);

    for (size_t i = 0; i < written_len; i++)
    {
        printf("%02X ", (unsigned int)buffer[i]);
    }

    printf("\n");

    return 0;
}
