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

void encode_u16(uint8_t *buffer, uint16_t value)
{
    buffer[0] = (uint8_t)(value >> 8);
    buffer[1] = (uint8_t)(value & 0xFF);
}

void encode_message(uint8_t *buffer, const struct Message *msg)
{
    buffer[0] = msg->typ;
    encode_u16(&buffer[1], msg->id);
    encode_u16(&buffer[3], msg->dane);
}

int main(void)
{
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

    struct Message msg =
    {
        .typ = 0x01,
        .id = 0x1234,
        .dane = 0xABCD
    };

    uint8_t buffer[5] = {0};
    encode_message(buffer, &msg);

    ssize_t n = sendto(fd, buffer, sizeof(buffer), 0, (const struct sockaddr *)&addr, sizeof(addr));
    
    if(n == -1)
    {
        perror("sendto");
        close(fd);
        return 1;
    }

    if (n != (ssize_t)sizeof(buffer))
    {
        fprintf(stderr, "Nieoczekiwana liczba wyslanych bajtow\n");
        close(fd);
        return 1;       
    }

    for (ssize_t i = 0; i < n; i++)
    {
        printf("%02X ", (unsigned int)buffer[i]);
    }

    printf("\nWysłano %zd bajtow\n", n);

    printf("\n");
    close(fd);

    return 0;
}