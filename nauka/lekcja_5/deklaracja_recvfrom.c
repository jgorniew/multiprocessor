#include <sys/types.h>
#include <sys/socket.h>
#include <stdint.h>
#include <stddef.h>

ssize_t recvfrom(
    int sockfd, // deskryptor gniazda UDP
    void *buf, // adres bufora do którego zapisujemy odebrane bajty
    size_t len, // pojemnosc bufora w bajtach
    int flags, // dodatkowe opcje na razie 0
    struct sockaddr *src_addr, // miejsce na adres nadawcy
    socklen_t *addrlen); // wskaznik na rozmiar struktury adresowej

// Przykład operacji odbierania
int main(void)
{
    uint8_t buffer[1024];
    int fd = 0;

    ssize_t n = recvfrom(
        fd,
        buffer,
        sizeof(buffer),
        0,
        NULL,
        NULL);

    (void)n;
    return 0;
}
/* Program przekazuje deskryptor gniazda fd, system zapisuje dane odebranego datagramu do buffer, sizeof(buffer) informuje system ze bufor ma pojemnosc 1024, a funkcja zwraca liczbe bajtow skopiowanych do bufora*/