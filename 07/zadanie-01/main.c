#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int main(){
    int sekretna_liczba, liczba, ilosc_prob, c;
    ilosc_prob = 0;
    srand((unsigned)time(NULL));
    sekretna_liczba = rand() % 100 + 1;
    printf("Program wybral jedna liczbe od 1 do 100, sprobuj zgadnac jaka to liczba: ");
    while(1){
        if(scanf("%d", &liczba) != 1){
            while((c = getchar()) != '\n' && c != EOF){}
            printf("To nie liczba!\n");
            continue;
        }
        if(liczba < 1 || liczba > 100){
            printf("Liczba poza zakresem\n");
            continue;
        }
        ilosc_prob++;
        if(liczba == sekretna_liczba){
            printf("Trafiono; liczba: %d, ilosc prob: %d\n", sekretna_liczba, ilosc_prob);
            break;
        }
        if(liczba < sekretna_liczba)
            printf("Wieksza\n");
        else
            printf("Mniejsza\n");
    }
    return 0;
}
