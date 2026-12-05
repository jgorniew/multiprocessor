#include <stdio.h>
#include <sys/socket.h> // socket(), AF_INTET, SOCK_DGRAM
#include <unistd.h> // close()

int main(void)
{
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    /* Tworzymy gniazdo sieciowe UDP
    AF_INET - czyli IPv4
    SOCK_DGRAM - komunikacja datagramowa
    0 - wybor protokolu UDP
    Funckcja socket() zwraca deskryptor gniazda czyli liczbe identyfikujaca gniazdo
    */
    if (fd == -1) // jezeli socket zwroci -1 to oznacza sie wystapil blad
    {
        perror("socket"); // wyswietli informacje o bledzie
        return 1; // konczy program z kodem bledu
    }

    printf("Utworzono gniazdo sieciowe: %d\n", fd);

    close(fd); // zamykamy gniazdo i zwalniamy jego deskryptor
    return 0;
}
