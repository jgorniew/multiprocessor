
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
        14,
        &header,
        payload,
        &written_len
    );

    if (result == -1)
    {
        printf("TEST OK: za maly bufor zostal odrzucony\n");
        return 0;
    }

    printf("TEST FAILED: nie odrzucono za malego bufora\n");
    return 1;
}
