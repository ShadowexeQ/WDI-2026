#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int main(){
    char kod[5], proba[5];
    int uzyte[4], wylosowana, liczba_prob, x, y, i, j;
    liczba_prob = 0;
    srand((unsigned)time(NULL));
    wylosowana = rand() % 10000;
    sprintf(kod, "%04d", wylosowana);
    while(1){
        if(scanf("%4s", proba) != 1)
            break;
        liczba_prob++;
        x = 0;
        y = 0;
        for(i = 0; i < 4; i++){
            if(proba[i] == kod[i]){
                x++;
                uzyte[i] = 1;
            }
            else
                uzyte[i] = 0;
        }
        for(i = 0; i < 4; i++){
            if(proba[i] == kod[i])
                continue;
            for(j = 0; j < 4; j++){
                if(!uzyte[j] && proba[i] == kod[j]){
                    y++;
                    uzyte[j] = 1;
                    break;
                }
            }
        }
        printf("%d | %d\n", x, y);
        if(x == 4){
            if(liczba_prob == 1)
                printf("Wygrana w 1 probie\n");
            else
                printf("Wygrana w %d probach\n", liczba_prob);
            break;
        }
    }
    return 0;
}
