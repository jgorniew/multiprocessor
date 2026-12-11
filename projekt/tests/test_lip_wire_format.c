#include "lip.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    const uint8_t expected[] = {
        0x4C, 0x50, // Magic
        0x01, // Version
        0x03, // Type: DATA
        0x01, // Flags: ACK_REQ
        0x01, // Logical Port
        0x00, 0x05, // Node ID
        0x00, 0x2A, // Sequence Number = 42
        0x00, 0x03, // Payload Length = 3
        0xAA, 0xBB, 0xCC
    };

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
    const uint8_t payload[] = {0xAA, 0xBB, 0xCC};
    uint8_t encoded[64] = {0};
    size_t written_len = 0;

    int result = lip_encode(encoded, sizeof(encoded), &header,
                            payload, &written_len);
    assert(result == 0);
    assert(written_len == sizeof(expected));
    assert(memcmp(encoded, expected, sizeof(expected)) == 0);
    puts("PASSED: exact wire bytes / big-endian encoding");

    lip_header_t decoded = {0};
    const uint8_t *decoded_payload = NULL;
    result = lip_decode(expected, sizeof(expected), &decoded, &decoded_payload);
    assert(result == 0);
    assert(decoded.magic == LIP_MAGIC);
    assert(decoded.version == LIP_VERSION);
    assert(decoded.type == LIP_TYPE_DATA);
    assert(decoded.flags == LIP_FLAG_ACK_REQ);
    assert(decoded.logical_port == 1);
    assert(decoded.node_id == 5);
    assert(decoded.seq == 42);
    assert(decoded.payload_len == 3);
    assert(decoded_payload != NULL);
    assert(memcmp(decoded_payload, payload, sizeof(payload)) == 0);
    puts("PASSED: decoding known wire bytes");

    return 0;
}
