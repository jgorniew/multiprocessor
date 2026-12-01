#include <stdio.h>
#include <stdint.h>

struct Urzadzenie
{
    uint16_t id;
    uint16_t port;
    uint8_t status;
};

int main(void)
{
    struct Urzadzenie node = {5, 8080, 1};

    printf("ID: %u\n", (unsigned int)node.id);
    printf("Port: %u\n", (unsigned int)node.port);
    printf("Status: %u\n", (unsigned int)node.status);

    return 0;
}