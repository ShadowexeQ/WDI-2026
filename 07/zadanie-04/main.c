#include <stdio.h>

int main(){
    int krag[30], odpadli[30];
    int n, cel, k, i, j, pozostalo, idx, znaleziono;
    znaleziono = 0;
    if(scanf("%d %d", &n, &cel) != 2 || n < 2 || n > 30 || cel < 1 || cel > n){
        printf("Bledne dane\n");
        return 1;
    }
    for(k = 1; k <= n; k++){
        for(i = 0; i < n; i++)
            krag[i] = i + 1;
        pozostalo = n;
        idx = 0;
        for(i = 0; i < n - 1; i++){
            idx = (idx + k - 1) % pozostalo;
            odpadli[i] = krag[idx];
            for(j = idx; j < pozostalo - 1; j++)
                krag[j] = krag[j + 1];
            pozostalo--;
            if(idx == pozostalo)
                idx = 0;
        }
        if(krag[0] == cel){
            printf("Krok: %d\n", k);
            printf("Odpadaja:");
            for(i = 0; i < n - 1; i++)
                printf(" %d", odpadli[i]);
            printf("\nPozostaje: %d\n", krag[0]);
            znaleziono = 1;
            break;
        }
    }
    if(!znaleziono)
        printf("brak\n");
    return 0;
}
