#include <stdio.h>
#include <stdint.h>
#include <arpa/inet.h>

int main(void)
{
    uint16_t a = 0x1234;

    uint16_t b = htons(a);
    uint16_t c = ntohs(b);

    printf("a = 0x%04X\n", (unsigned int)a);
    printf("b = 0x%04X\n", (unsigned int)b);
    printf("c = 0x%04X\n", (unsigned int)c);

    return 0;
}