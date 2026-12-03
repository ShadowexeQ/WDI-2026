#include <stdio.h>
#define ROZMIAR 4
void quick_sort(int tab[], int lewy, int prawy){
    int i,j,pivot, temp;
    if(lewy<prawy){
    pivot = prawy;
    i = lewy;
    for(j=lewy; j<prawy; j++)
        if(tab[j]<tab[pivot]){
            temp = tab[j];
            tab[j] = tab[i];
            tab[i++] = temp;
        }
    temp = tab[i];
    tab[i] = tab[prawy];
    tab[prawy] = temp;

    quick_sort(tab, lewy, i-1);
    quick_sort(tab, i+1, prawy);
    }
}
int main(){
    int tablica[ROZMIAR][ROZMIAR];
    int i,j;
    printf("Wczytaj tablice: \n");
    for(i = 0; i<ROZMIAR; i++)
        for(j=0; j<ROZMIAR; j++)
            scanf("%d", &tablica[i][j]);
    for(i=0; i<ROZMIAR; i++)
        quick_sort(tablica[i], 0, ROZMIAR-1);
    for(i = 0; i<ROZMIAR; i++){
        printf("\n");
        for(j=0; j<ROZMIAR; j++)
            printf("%d ", tablica[i][j]);
        }
    return 0;
}
