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
    } else
    {
        printf("Gniazdo UDP utworzone poprawnie\n");
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));

    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int wynik = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
    if (wynik == -1)
    {
        perror("bind");
        close(fd);
        return 1;
    }

    printf("Przypisano adres %s i port %d\n", inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));
    close(fd);

    return 0;
}