#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#define ROZMIAR 10
int main(){
    int tablica[ROZMIAR][ROZMIAR][ROZMIAR];
    int i,j,m;
    srand(time(NULL));
    for(i = 0; i<ROZMIAR; i++)
        for(j=0; j<ROZMIAR; j++)
            for(m=0; m<ROZMIAR; m++)
            tablica[i][j][m] = rand() %10;
    for(i = 0; i<ROZMIAR; i++){
        printf("Warstwa %d: \n", i+1);
        for(j=0; j<ROZMIAR; j++){
            for(m=0; m<ROZMIAR; m++)
            printf("| %d ", tablica[i][j][m]);
            printf("|\n");
        }
    }
    return 0;
}
