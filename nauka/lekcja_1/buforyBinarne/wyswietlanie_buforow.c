#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t buffer[4] = {0x01, 0x0A, 0xFF, 0x20};

    for (int i = 0; i < 4; i++)
    {
        printf("%02X ", (unsigned int)
        /*
        X - zapis szesnastkowy wielkimi literami
        2 - minimalna szerokosc poola wynosi 2 znaki
        0 - brakujace miejsca uzupelnia zerami
        */
        buffer[i]);
    }

    printf("\n");

    return 0;
}
