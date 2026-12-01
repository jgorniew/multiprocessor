#include <stdio.h>
#include <stdint.h>

struct Wezel
{
    uint16_t id;
    uint16_t port;
    uint8_t aktywny;
};

int main(void)
{
    struct Wezel wezel1 = {1, 5000, 1};

    printf("ID: %u\n", wezel1.id);
    printf("PORT: %u\n", wezel1.port);
    printf("AKTYWNY: %u\n", wezel1.aktywny);

    wezel1.port = 6000;
    wezel1.aktywny = 0;

    printf("ID: %u\n", wezel1.id);
    printf("PORT: %u\n", wezel1.port);
    printf("AKTYWNY: %u\n", wezel1.aktywny);

    printf("Rozmiar struktury: %u\n", (unsigned int)sizeof(wezel1));

    return 0;
}