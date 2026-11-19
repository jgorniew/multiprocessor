#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t a = 255;
    uint16_t b = 1000;
    uint32_t c = 70000;

    printf("a = %u, rozmiar = %zu bajtow\n",(unsigned int)a, sizeof(a));
    printf("b = %u, rozmiar = %zu bajtow\n",(unsigned int)b, sizeof(b));
    printf("c = %u, rozmiar = %zu bajtow\n",(unsigned int)c, sizeof(c));
    printf("a w HEX: %X\n", a);

    printf("%u\n", (unsigned int)b); // 1000 wartosc
    printf("%u\n", sizeof(b)) // 2 rozmiar w bajtach, 2 bajty = 16 bitow
    return 0;
}