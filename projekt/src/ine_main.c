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
    int fd = socket (AF_INET, SOCK_DGRAM, 0);
    if (fd == -1)
    {
        perror("socket");
        return -1;
    }

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(40000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int bind_result = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
    if (bind_result == -1)
    {
        perror("bind");
        close(fd);
        return 1;
    }

    uint8_t buffer[100] = {0};
    struct sockaddr_in sender = {0};
    socklen_t sender_len = sizeof(sender);
    
    ssize_t received = recvfrom(fd, buffer, sizeof(buffer), 0, (struct sockaddr *)&sender, &sender_len);
    if (received == -1)
    {
        perror("recvfrom");
        close(fd);
        return 1;
    }

    lip_header_t header = {0};
    const uint8_t *payload = NULL;

    int result = lip_decode(
    buffer,
    (size_t)received,
    &header,
    &payload
    );

    if (result == -1)
    {
        printf("Invalid LIP frame\n");
        close(fd);
        return 1;
    }

    printf("Received LIP frame:\n");
    printf("Type: %u\n", (unsigned)header.type);
    printf("Node ID: %u\n", (unsigned)header.node_id);
    printf("Logical Port: %u\n", (unsigned)header.logical_port);
    printf("Sequence: %u\n", (unsigned)header.seq);

    close(fd);
    return 0;
}