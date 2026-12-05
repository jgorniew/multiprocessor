#include <sys/types.h>
#include <sys/socket.h>

ssize_t recvfrom(
    int sockfd, // deskryptor gniazda UDP
    void *buf, // adres bufora do którego zapisujemy odebrane bajty
    size_t len,
    int flags,
    struct sockaddr *src_addr,
    socklen_t *addrlen);