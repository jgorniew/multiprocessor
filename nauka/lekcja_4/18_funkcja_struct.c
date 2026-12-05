#include <stdio.h>
#include <stdint.h>

struct Wezel
{
    uint16_t id;
    uint16_t port;
    uint8_t aktywny;
};

void ustaw_port(struct Wezel *w, uint16_t nowy_port)
{
    (*w).port = nowy_port;
    // Zmienia pole port struktury wskazywanej przez w na wartosc nowy_port
    // (*w).port = nowy_port to to samo co w->port = nowy_port
}

void dezaktywuj(struct Wezel *w)
{
    (*w).aktywny = 0;
}

int main(void)
{
    struct Wezel wezel = {1, 5000, 1};

    printf("Stan początkowy:\n");
    printf("ID: %u\n", (unsigned int)wezel.id);
    printf("PORT: %u\n", (unsigned int)wezel.port);
    printf("AKTYWNY: %u\n", (unsigned int)wezel.aktywny);

    printf("\n");

    ustaw_port(&wezel, 8000); // odnoszę się do miejsca w pamięci gdzie jest zapisany obiekt wezel, i ustawiam jego wartosc port = 8000

    dezaktywuj(&wezel); // odnoszę się do miejsca w pamięci gdzie jest zapisany obiekt wezel, zmieniam wartosc aktywny na 0

    printf("Po modyfikacji:\n");
    printf("ID: %u\n", (unsigned int)wezel.id);
    printf("PORT: %u\n", (unsigned int)wezel.port);
    printf("AKTYWNY: %u\n", (unsigned int)wezel.aktywny);

    return 0;
}