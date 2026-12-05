#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>

int bind(int sockfd, const struct sockaddr *addr, socklen_t addrlen);
/* 
sockfd - deskryptor gniazda z socket()
addr - wskaznik do struktury opisujacej lokalny adres
addrlen - rozmiar tej struktury w bajtach
*/

int main(void)
{
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    /*Zerujemy pamiec struktury, stosujemy &addr poniewaz memset() oczekuje adresu poczatku obszaru pamieci*/

    addr.sin_family = AF_INET; // Ustawiamy rodzine adresow na IPv4
    addr.sin_port = htons(5000); // Ustawiamy port 5000 konwertujac liczbe do sieciowej kolejnosci bajtow na pomoca htons()
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // Ustawiamy adres loopback 127.0.0.1 INADDR_LOOPBACK to jest stala reprezentujaca ten adres dla IPv4 a hton() przygotowywuje jej 32-bitowa reprezentacje do kolejnosci sieciowej

    return 0;
}