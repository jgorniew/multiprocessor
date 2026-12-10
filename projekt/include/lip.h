#ifndef LIP_H
#define LIP_H

#include <stdint.h>
#include <stddef.h>

#define LIP_MAGIC 0x4c50u
#define LIP_VERSION 1u
#define LIP_TIMEOUT_MS 200u
#define LIP_MAX_RETRANSMISSIONS 3u
#define LIP_NODE_UNREGISTERED 0xFFFFu
#define LIP_PORT_NONE 0xFFu
#define LIP_HEADER_BASE_SIZE 10u
#define LIP_HEADER_SIZE 12u

#define LIP_FLAG_ACK_REQ (1u << 0) // 0x01
#define LIP_FLAG_RETX (1u << 1) // 0x02
#define LIP_FLAG_TRACE (1u << 2) //0x04
#define LIP_ALLOWED_FLAGS (LIP_FLAG_ACK_REQ | LIP_FLAG_RETX | LIP_FLAG_TRACE)

typedef struct {
    uint16_t magic; // 16b
    uint8_t version; // 8b
    uint8_t type; // 8b
    uint8_t flags; // 8b
    uint8_t logical_port; // 8b
    uint16_t node_id; // 16b
    uint16_t seq; // 16b
    uint16_t payload_len; // 16b
} lip_header_t;

typedef enum {
    LIP_TYPE_RESERVED = 0x00,
    LIP_TYPE_REGISTER = 0x01,
    LIP_TYPE_CONFIG = 0x02,
    LIP_TYPE_DATA = 0x03,
    LIP_TYPE_ACK = 0x04,
    LIP_TYPE_DIAG = 0x05,
    LIP_TYPE_ERROR = 0x06
} lip_message_type_t;

typedef enum {
    LIP_NODE_RESERVED = 0x00,
    LIP_NODE_CPU = 0x01,
    LIP_NODE_IO = 0x02
} lip_node_type_t;

typedef enum {
    LIP_DIAG_DEBUG = 0,
    LIP_DIAG_INFO = 1,
    LIP_DIAG_WARNING = 2,
    LIP_DIAG_ERROR = 3
} lip_diag_level_t;

typedef enum {
    LIP_ERR_INVALID_PORT = 1,
    LIP_ERR_NOT_REGISTERED = 2,
    LIP_ERR_INVALID_STATE = 3,
    LIP_ERR_NODE_UNAVAILABLE = 4,
    LIP_ERR_BUFFER_FULL = 5,
    LIP_ERR_INVALID_PAYLOAD = 6,
    LIP_ERR_REGISTRATION_FULL = 7
} lip_error_code_t;

int lip_encode (uint8_t *buffer, size_t bufffer_capacity, const lip_header_t *header, const uint8_t *payload, size_t *written_len);

int lip_decode(const uint8_t *buffer, size_t buffer_len, lip_header_t *header, const uint8_t **payload);

#endif