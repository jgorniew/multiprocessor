#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t a = 255;
    uint16_t b = 1000;
    uint32_t c = 70000;

    printf("a = %u, rozmar = %zu bajtow\n",a, sizeof(a));
    printf("b = %u, rozmiar = %zu bajtow\n", sizeof(b));
    printf("c = %u, rozmiar = %zu bajtow\n", sizeof(c));
    printf("a w HEX: %X", a);

    return 0;
}