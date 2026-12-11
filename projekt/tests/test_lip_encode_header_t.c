#include "lip.h"
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

int main(void)
{
    lip_header_t header = {
        .magic = LIP_MAGIC,
        .version = LIP_VERSION,
        .type = LIP_TYPE_DATA,
        .flags = LIP_FLAG_ACK_REQ,
        .logical_port = 1,
        .node_id = 5,
        .seq = 42,
        .payload_len = 3
    };

    uint8_t payload[] = {0xAA, 0xBB, 0xCC};
    uint8_t buffer[64] = {0};
    size_t written_len = 0;

    int lip_result = lip_encode(buffer, sizeof(buffer), &header, payload, &written_len
    );

    assert(lip_result == 0);
    assert(written_len == 15);

    printf("written_len = %zu\n", written_len);

    lip_header_t decoded_header = {0};
    const uint8_t *decoded_payload = NULL;

    lip_result = lip_decode(
        buffer,
        written_len,
        &decoded_header,
        &decoded_payload
    );

    assert(lip_result == 0);

    assert(decoded_header.magic == header.magic);
    assert(decoded_header.version == header.version);
    assert(decoded_header.type == header.type);
    assert(decoded_header.flags == header.flags);
    assert(decoded_header.logical_port == header.logical_port);
    assert(decoded_header.node_id == header.node_id);
    assert(decoded_header.seq == header.seq);
    assert(decoded_header.payload_len == header.payload_len);

    assert(decoded_payload != NULL);

    assert(decoded_payload[0] == 0xAA);
    assert(decoded_payload[1] == 0xBB);
    assert(decoded_payload[2] == 0xCC);

    printf("PASSED: LIP encode/decode\n");

    return 0;
}
