#include <stdio.h>
#include <sys/socket.h>  // socket(), bind()
#include <unistd.h> // close()
#include <netinet/in.h> //sockaddr_in, INADDR_LOOPBACK
#include <arpa/inet.h> // htons(), htonl()
#include <string.h> // memset()
#include <stdint.h>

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

    if (n < 2)
    {
        fprintf(stderr, "Blad: datagram jest za krotki\n");
        close(fd);
        return 1;
    }

    if (n >= 2)
    {
        uint16_t id = ((uint16_t)buffer[0] << 8) | buffer[1];
        printf("ID 0x%04X\n", (unsigned int)id);
    }

    for (ssize_t i = 0; i < n; i ++)
    {
        printf("%02X ", (unsigned int)buffer[i]);
    }

    printf("\n");
    close(fd);

    return 0;
}