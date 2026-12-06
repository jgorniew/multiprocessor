#include <stdio.h>
#include <sys/socket.h>  // socket(), bind()
#include <unistd.h> // close()
#include <netinet/in.h> //sockaddr_in, INADDR_LOOPBACK
#include <arpa/inet.h> // htons(), htonl()
#include <string.h> // memset()
#include <stdint.h>

struct Message
{
    uint8_t typ;
    uint16_t id;
    uint16_t dane;
};

uint16_t decode_u16(const uint8_t *buffer)
{
    return ((uint16_t)buffer[0] << 8 | buffer[1]);
}

int decode_message(struct Message *msg, const uint8_t *buffer, size_t buffer_len)
{
    if (buffer_len == 5)
    {
        msg->typ = buffer[0];
        msg->id = decode_u16(&buffer[1]);
        msg->dane = decode_u16(&buffer[3]);

        return 0;
    }else
    {
        return -1;   
    }
}

int main(void)
{   
    struct Message msg = {0};

    int fd = socket(AF_INET, SOCK_DGRAM, 0);

    if (fd == -1)
    {
        perror("socket");
        return 1;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));

    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int bind_result = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
    if (bind_result == -1)
    {
        perror("bind");
        close(fd);
        return 1;
    }

    uint8_t buffer[100] = {0};
    
    printf("Oczekiwanie na datagram UDP...\n");

    // deklaracja n i wywołanie recvfrom()
    ssize_t n = recvfrom(fd, buffer, sizeof(buffer), 0, NULL, NULL);
    if (n == -1)
    {
        perror("recvfrom");
        close(fd);
        return 1;
    }

    printf("Odebrano %zd bajtow\n", n);

    int result = decode_message(&msg, buffer, (size_t)n);
    if (result != 0)
    {   
        printf("\nODRZUCONO\n");
        close(fd);
        return 1;
    }else
    {
        printf("Typ: 0x%02X\n", (unsigned int)msg.typ);
        printf("ID: 0x%04X\n", (unsigned int)msg.id);
        printf("Dane 0x%04X\n", (unsigned int)msg.dane);

        printf("\n");
        close(fd);
        return 0;
    }
}