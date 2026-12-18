#include "lip.h"

#include <stdio.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(void)
{
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == -1)
    {
        perror("socket");
        return 1;
    }

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(40000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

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

    uint8_t buffer[100] = {0};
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
        fprintf(stderr, "lip_encode failed\n");
        close(fd);
        return 1;
    }

    ssize_t sent = sendto(
        fd,
        buffer,
        written_len,
        0,
        (const struct sockaddr *)&addr,
        sizeof(addr)
    );

    if (sent == -1)
    {
        perror("sendto");
        close(fd);
        return 1;
    }

    if ((size_t)sent != written_len)
    {
        fprintf(stderr, "Unexpected number of sent bytes\n");
        close(fd);
        return 1;
    }

    printf("Sent LIP frame: %zd bytes\n", sent);
    printf("Type: %u\n", (unsigned)header.type);
    printf("Node ID: %u\n", (unsigned)header.node_id);
    printf("Sequence: %u\n", (unsigned)header.seq);

    close(fd);
    return 0;
}
