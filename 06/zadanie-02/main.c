#include <stdio.h>
#define ROZMIAR 6
void wczytaj(int tab[][ROZMIAR], int wiersze, int kolumny){
    int i,j;
    printf("Wczytaj wartosci do macierzy %dx%d\n", wiersze, kolumny);
    for(i = 0; i<wiersze; i++)
        for(j=0; j<kolumny; j++)
            scanf("%d", &tab[i][j]);
}
void wyswietl(int tab[][ROZMIAR], int wiersze, int kolumny){
    int i,j;
    printf("Wartosci macierzy %dx%d:\n", wiersze, kolumny);
    for(i = 0; i<wiersze; i++){
        for(j=0; j<kolumny; j++)
            printf("%d ", tab[i][j]);
        printf("\n");
    }
}
void wyswietl_transpozycje(int tab[][ROZMIAR], int wiersze, int kolumny){
    int i, j;
    printf("Transpozycja macierzy %dx%d:\n", wiersze, kolumny);
    for(i = 0; i<kolumny; i++){
        for(j=0; j<wiersze; j++)
            printf("%d ", tab[j][i]);
        printf("\n");
    }
}
int main(){
    int tablica[ROZMIAR][ROZMIAR];
    int wiersze, kolumny;
    printf("Podaj ilosc wierszy (1-6): ");
    scanf("%d", &wiersze);
    printf("Podaj ilosc kolumn (1-6): ");
    scanf("%d", &kolumny);
    if(wiersze > ROZMIAR || kolumny >  ROZMIAR || wiersze < 1 || kolumny < 1)
        return 0;
    wczytaj(tablica, wiersze, kolumny);
    wyswietl_transpozycje(tablica, wiersze, kolumny);
    return 0;
}
