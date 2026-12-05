#include <stdio.h>

// Definicja struktury Wezel.
// Kazda zmienna tego typu posiada pole port typu int.
struct Wezel
{
    int port;
};

// METODA 1: Przekazywanie struktury przez wartosc

void zmien1(struct Wezel w)
{
    // Funkcja otrzymuje KOPIE struktury a.
    // Zmienna w jest niezaleznym obiektem w pamieci.

    printf("Adres kopii w: %p\n", (void *)&w);

    w.port = 8000;

    // Zmieniamy tylko kopie, a nie oryginal.
    printf("Wartosc w funkcji: %d\n", w.port);

    // Po zakonczeniu funkcji lokalna kopia w
    // przestaje istniec.
}

// METODA 2: Przekazywanie struktury przez wskaznik

void zmien2(struct Wezel *w)
{
    // Funkcja otrzymuje adres oryginalnej struktury a.
    // Wskaznik w wskazuje na strukture a w main().

    printf("Adres wskazywanej struktury: %p\n", (void *)w);

    w->port = 8000;

    // Operator -> pozwala dostac sie do pola struktury za pomoca wskaznika.
    // w->port = 8000; jest rownowazne: (*w).port = 8000;
    // Zmieniamy oryginalna strukture a.

    printf("Wartosc w funkcji: %d\n", w->port);
}

int main(void)
{
    // Tworzymy strukture a i inicjalizujemy port.
    struct Wezel a = {5000};

    printf("Wartosc poczatkowa: %d\n", a.port);
    printf("Adres struktury a: %p\n", (void *)&a);

    // TEST 1: Przekazywanie przez wartosc

    printf("\n--- TEST 1: PRZEZ WARTOSC ---\n");

    // Przekazujemy kopie calej struktury.
    zmien1(a);

    // Oryginal pozostaje niezmieniony.
    printf("Wartosc po funkcji: %d\n", a.port);

    // Wynik: 5000

    // TEST 2: Przekazywanie przez wskaznik

    printf("\n--- TEST 2: PRZEZ WSKAZNIK ---\n");

    // Operator & pobiera adres struktury a.
    // Przekazujemy ten adres do funkcji.
    zmien2(&a);

    // Oryginal zostal zmodyfikowany.
    printf("Wartosc po funkcji: %d\n", a.port);

    // Wynik: 8000

    return 0;
}