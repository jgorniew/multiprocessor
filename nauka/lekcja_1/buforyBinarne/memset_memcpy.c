
#include <stdio.h>
#include <stdint.h>
#include <string.h> // potrzebna do memset() i memcpy()

int main(void)
{
    uint8_t buffer[4] = {1, 2, 3, 4};

    memset(buffer, 0, sizeof(buffer));
    // trzeci element memset okresla liczbe bajtow, a nie elementow tablicy, dla uint8_t to to samo ale dla int[] juz nie
    for (int i = 0; i < 4; i++)
    {
        printf("%u ", (unsigned int)buffer[i]);
    }

    printf("\n");

    uint8_t source[4] = {10, 20, 30, 40};
    uint8_t destination[4] = {0};

    memcpy(destination, source, sizeof(source));
    // sluzy do kopiowania okreslonej liczby bajtow z jednego obszaru pamieci do drugiego
    return 0;
}
