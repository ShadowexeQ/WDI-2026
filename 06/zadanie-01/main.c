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
int sprawdz(int A[][ROZMIAR], int B[][ROZMIAR]){
    
}
int main(){
    int A[ROZMIAR][ROZMIAR];
    int B[ROZMIAR][ROZMIAR];
    while(1){
        printf("Wybierz opcje:\n");
        printf("1. Wczytaj A:\n");
        printf("2. Wczytaj B:\n");
        printf("3. Wyswietl\n");
        printf("4. Mnozenie dwoch macierzy (Cauch'ego)\n");
        scanf("%d", &opcja);
        switch(opcja){
            case 1: break;
            case 2: break;
            case 3: break;
            default: return 0;
        }
    }
    return 0;
}
