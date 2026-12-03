#include <stdio.h>
#define ROZMIAR 4
int main(){
    int tablica[ROZMIAR][ROZMIAR];
    int i,j;
    printf("Wczytaj tablice: \n");
    for(i = 0; i<ROZMIAR; i++)
        for(j=0; j<ROZMIAR; j++)
            scanf("%d", &tablica[i][j]);
    for(i = 0; i<ROZMIAR; i++){
        printf("\n");
        for(j=0; j<ROZMIAR; j++)
            printf("%d ", tablica[i][j]);
            
        }
    return 0;
}
