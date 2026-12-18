#include "lip.h"
#include <stdio.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <poll.h>
#include "ine.h"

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

    struct pollfd pfd = {0};
    pfd.fd = fd;
    pfd.events = POLLIN;


    uint8_t buffer[100] = {0};
    
    unsigned valid_frames = 0;
    short error_mask = (POLLERR | POLLHUP | POLLNVAL);

    ine_node_t nodes[10] = {0};

    while (valid_frames < 10)
    {
        struct sockaddr_in sender = {0};
        socklen_t sender_len = sizeof(sender);

        int poll_results = poll(&pfd, 1, 1000);
        if (poll_results == -1)
        {
            perror("poll");
            close(fd);
            return 1;
        }
        else if (poll_results == 0)
        {
            printf("Timeout\n");
            continue;
        }
        else if ((error_mask & pfd.revents) != 0)
        {
            fprintf(stderr, "Socket error, revents = 0x%04X\n", (unsigned)pfd.revents);
            close(fd);
            return 1;
        }
        else if (pfd.revents & POLLIN)
        {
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
                continue;
            }

            printf("Received LIP frame:\n");
            printf("Type: %u\n", (unsigned)header.type);
            printf("Node ID: %u\n", (unsigned)header.node_id);
            printf("Logical Port: %u\n", (unsigned)header.logical_port);
            printf("Sequence: %u\n", (unsigned)header.seq);



            valid_frames++;
        }
    }
    close(fd);
    return 0;
}