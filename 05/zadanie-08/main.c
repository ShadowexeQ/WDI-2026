#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#define ROZMIAR 3
int main(){
    int tablica[ROZMIAR][ROZMIAR][ROZMIAR][ROZMIAR][ROZMIAR];
    int *p = &tablica[0][0][0][0][0];
    int i;
    int ZBIOR, ZESTAW, KOSTKA, WARSTWA, WIERSZ, wybor;
    srand(time(NULL));
    for(i = 0; i<243; i++)
        p[i] = rand() %10;
    while(1){
        printf("Wybierz opcje:\n");
        printf("1. Wyswietl\n");
        printf("2. Edytuj\n");
        printf("3. Wyjscie\n");
        printf("Wybor: ");
        scanf("%d", &wybor);
        switch(wybor){
            case 1: 
            printf("Podaj zbior (1-3): ");
            scanf("%d", &ZBIOR);
            printf("Podaj zestaw (1-3): ");
            scanf("%d", &ZESTAW);
            printf("Podaj kostke (1-3): ");
            scanf("%d", &KOSTKA);
            printf("Podaj warstwe (1-3): ");
            scanf("%d", &WARSTWA);
            printf("Podaj wiersz (1-3): ");
            scanf("%d", &WIERSZ);
            printf("Wartosc: %d\n", tablica[ZBIOR-1][ZESTAW-1][KOSTKA-1][WARSTWA-1][WIERSZ-1]);
            break;
            case 2: 
            printf("Podaj zbior (1-3): ");
            scanf("%d", &ZBIOR);
            printf("Podaj zestaw (1-3): ");
            scanf("%d", &ZESTAW);
            printf("Podaj kostke (1-3): ");
            scanf("%d", &KOSTKA);
            printf("Podaj warstwe (1-3): ");
            scanf("%d", &WARSTWA);
            printf("Podaj wiersz (1-3): ");
            scanf("%d", &WIERSZ);
            printf("Podaj nowa wartosc: ");
            scanf("%d", &tablica[ZBIOR-1][ZESTAW-1][KOSTKA-1][WARSTWA-1][WIERSZ-1]);
            break;
            case 3: return 0;
            default: printf("Nieprawidlowa opcja!\n");
        }
    }
    return 0;
}
