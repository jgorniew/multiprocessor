#include <stdio.h>

int kwadrat(int x){
    int wynik = x * x;
    return wynik;
}

void powitanie(void){
    printf("Program uruchomiony\n");
}

int main(void){
    int x = 7;
    int wynik = kwadrat(x);

    powitanie();
    printf("Kwadrat liczby %d : %d\n", x, wynik);

    return 0;
}