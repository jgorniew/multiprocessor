#include <sys/types.h>
#include <sys/socket.h>
#include <stdint.h>
#include <stddef.h>

ssize_t sendto(
    int sockfd, // deskryptor gniazda UDP
    const void *buf, // adres danych do wysłania
    size_t len, // liczba bajtow do wyslania
    int flags, // opcje wyslania
    const struct sockaddr *dest_addr, // addres odbiorcy
    socklen_t addrlen // rozmiar struktury adresowej odbiorcy
);