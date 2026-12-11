#include "lip.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static void expect_invalid(const char *name, const uint8_t *buffer, size_t len)
{
    lip_header_t decoded = {0};
    const uint8_t *decoded_payload = NULL;

    int result = lip_decode(buffer, len, &decoded, &decoded_payload);
    if (result != -1)
    {
        fprintf(stderr, "FAILED: %s (lip_decode returned %d)\n", name, result);
        assert(result == -1);
    }
    printf("PASSED: %s\n", name);
}

static void expect_invalid_byte(const char *name, const uint8_t *valid,
                                size_t len, size_t offset, uint8_t value)
{
    uint8_t modified[64];
    assert(len <= sizeof(modified));
    assert(offset < len);

    memcpy(modified, valid, len);
    modified[offset] = value;
    expect_invalid(name, modified, len);
}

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
    uint8_t valid[64] = {0};
    uint8_t modified[64] = {0};
    size_t written_len = 0;
    lip_header_t decoded = {0};
    const uint8_t *decoded_payload = NULL;

    int result = lip_encode(valid, sizeof(valid), &header, payload, &written_len);
    assert(result == 0);
    assert(written_len == 15);
    assert(lip_decode(valid, written_len, &decoded, &decoded_payload) == 0);
    printf("PASSED: control - valid DATA\n");

    expect_invalid("T01 - short header", valid, 11);
    expect_invalid_byte("T02 - wrong Magic", valid, written_len, 0, 0x00);
    expect_invalid_byte("T03 - wrong Version", valid, written_len, 2, 0x02);
    expect_invalid_byte("T04 - unknown Type", valid, written_len, 3, 0x07);
    expect_invalid_byte("T05 - wrong Payload Length", valid, written_len, 11, 0x02);
    expect_invalid_byte("T06 - reserved Flags bit", valid, written_len, 4, 0x08);
    expect_invalid_byte("T07 - RETX without ACK_REQ", valid, written_len, 4, 0x02);
    expect_invalid_byte("T08 - DATA without ACK_REQ", valid, written_len, 4, 0x00);

    memcpy(modified, valid, written_len);
    modified[3] = LIP_TYPE_ACK;
    modified[4] = 0x00;
    expect_invalid("T09 - ACK with payload", modified, written_len);

    expect_invalid_byte("T10 - REGISTER with 3-byte payload", valid,
                        written_len, 3, LIP_TYPE_REGISTER);

    memcpy(modified, valid, written_len);
    modified[3] = LIP_TYPE_ERROR;
    modified[4] = 0x00;
    expect_invalid("T11 - ERROR with 3-byte payload", modified, written_len);

    lip_header_t ack_header = header;
    ack_header.type = LIP_TYPE_ACK;
    ack_header.flags = 0x00;
    ack_header.payload_len = 0;
    uint8_t ack[64] = {0};
    size_t ack_len = 0;
    result = lip_encode(ack, sizeof(ack), &ack_header, NULL, &ack_len);
    assert(result == 0);
    assert(ack_len == 12);
    assert(lip_decode(ack, ack_len, &decoded, &decoded_payload) == 0);

    expect_invalid_byte("T12 - ACK with ACK_REQ", ack, ack_len, 4, 0x01);
    expect_invalid_byte("T13 - DIAG without Level", ack, ack_len,
                        3, LIP_TYPE_DIAG);

    memcpy(modified, valid, written_len);
    modified[3] = LIP_TYPE_DIAG;
    expect_invalid("T14 - DIAG with ACK_REQ", modified, written_len);

    memcpy(modified, valid, written_len);
    modified[3] = LIP_TYPE_CONFIG;
    modified[4] = 0;
    expect_invalid("T15 - CONFIG without ACK_REQ", modified, written_len);

    lip_header_t error_header = header;
    error_header.type = LIP_TYPE_ERROR;
    error_header.payload_len = 1;
    uint8_t one_byte_payload[] = {0x01};
    uint8_t error_frame[64] = {0};
    size_t error_len = 0;
    result = lip_encode(error_frame, sizeof(error_frame), &error_header,
                        one_byte_payload, &error_len);
    assert(result == 0);
    expect_invalid("T16 - ERROR with ACK_REQ", error_frame, error_len);

    lip_header_t reg_header = header;
    reg_header.type = LIP_TYPE_REGISTER;
    reg_header.flags = 0x00;
    reg_header.payload_len = 1;
    uint8_t register_frame[64] = {0};
    size_t register_len = 0;
    result = lip_encode(register_frame, sizeof(register_frame), &reg_header,
                        one_byte_payload, &register_len);
    assert(result == 0);
    expect_invalid("T17 - REGISTER without ACK_REQ", register_frame, register_len);

    printf("ALL NEGATIVE LIP DECODE TESTS PASSED\n");
    return 0;
}
