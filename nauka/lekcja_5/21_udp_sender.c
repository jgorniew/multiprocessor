#include <stdio.h>
#include <sys/socket.h>  // socket(), bind()
#include <unistd.h> // close()
#include <netinet/in.h> //sockaddr_in, INADDR_LOOPBACK
#include <arpa/inet.h> // htons(), htonl()
#include <string.h> // memset()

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

    uint8_t dane[5] = {0x01, 0x12, 0x34, 0xAB, 0xCD};

    ssize_t n = sendto(fd, dane, sizeof(dane), 0, (const struct sockaddr *)&addr, sizeof(addr));
    if (n != (ssize_t)sizeof(dane))
    {
        perror("sendto");
        close(fd);
        return 1;       
    }

    for (ssize_t i = 0; i < n; i++)
    {
        printf("%02X ", (unsigned int)dane[i]);
    }

    printf("\nWysłano %zd bajtow\n", n);

    printf("\n");
    close(fd);

    return 0;
}