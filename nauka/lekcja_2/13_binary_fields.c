#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <arpa/inet.h>

int main(void)
{
    uint8_t buffer[5] = {0};
    buffer[0] = 0x01;
    uint16_t id = 0x1234;
    uint16_t counter = 0xABCD;
    uint16_t network_id = htons(id);
    uint16_t network_counter = htons(counter);

    printf("%04X\n", (unsigned int)id);
    memcpy(buffer + 1, &network_id, sizeof(id));
    memcpy(buffer + 3, &network_counter, sizeof(network_counter));

    for(int i = 0; i < 5; i++)
    {
        printf("%02X ", buffer[i]);
    }

    printf("\nRozmiar bufforwa %zu Bajtow\n", sizeof(buffer));

    return 0;
}