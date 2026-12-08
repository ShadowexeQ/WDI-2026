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
int sprawdz(int kolA, int wierB){
    if(kolA == wierB)
        return 0;
    return 1;
}
int mnozenie_cauchego(int A[][ROZMIAR], int B[][ROZMIAR], int wierA, int wierB, int kolA, int kolB, int C[][ROZMIAR]){
    int i, j, k;
    if(sprawdz(kolA, wierB))
        return -1;
    for(i = 0; i< wierA; i++)
        for(j = 0; j< kolB; j++){
            C[i][j] = 0;
            for(k = 0; k< kolA; k++)
                C[i][j] += A[i][k]* B[k][j];
        }
    return 0;
}
int main(){
    int A[ROZMIAR][ROZMIAR] = {0};
    int B[ROZMIAR][ROZMIAR] = {0};
    int C[ROZMIAR][ROZMIAR] = {0};
    int kolA, kolB, wierA, wierB, opcja;
    char wybierz;
    kolA = 0;
    kolB = 0;
    wierA = 0;
    wierB = 0;
    while(1){
        printf("Wybierz opcje:\n");
        printf("1. Wczytaj A:\n");
        printf("2. Wczytaj B:\n");
        printf("3. Wyswietl\n");
        printf("4. Mnozenie dwoch macierzy (Cauch'ego)\n");
        scanf("%d", &opcja);
        switch(opcja){
            case 1: 
            printf("Podaj liczbe wierszy dla macierzy A (1-6): ");
            scanf("%d", &wierA);
            printf("Podaj liczbe kolumn dla macierzy A (1-6): ");
            scanf("%d", &kolA);
            if (wierA < 1 || wierA > ROZMIAR || kolA < 1 || kolA > ROZMIAR) {
                printf("Niepoprawne dane!\n");
                wierA = 0;
                kolA = 0;
                break;
            }
            wczytaj(A, wierA, kolA);
            break;
            case 2:  
            printf("Podaj liczbe wierszy dla macierzy B (1-6): ");
            scanf("%d", &wierB);
            printf("Podaj liczbe kolumn dla macierzy B (1-6): ");
            scanf("%d", &kolB);
            if (wierB < 1 || wierB > ROZMIAR || kolB < 1 || kolB > ROZMIAR) {
                printf("Niepoprawne dane!\n");
                wierB = 0;
                kolB = 0;
                break;
            }
            wczytaj(B, wierB, kolB);
            break;
            case 3: 
            printf("Ktora macierz? (A, B czy C): ");
            scanf(" %c", &wybierz);
            if(wybierz == 'A' || wybierz == 'a')
                wyswietl(A, wierA, kolA);
            else if(wybierz == 'B' || wybierz == 'b')
                wyswietl(B, wierB, kolB);
            else if(wybierz == 'C' || wybierz == 'c')
                wyswietl(C, wierA, kolB);
            break;
            case 4:
            if(mnozenie_cauchego(A, B, wierA, wierB, kolA, kolB, C) == 0){
                printf("Wynik: \n");
                wyswietl(C, wierA, kolB);
            }
            else
                printf("Mnozenie niemozliwe\n");
            break;
            default: return 0;
        }
    }
    return 0;
}
