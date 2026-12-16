#include <stdio.h>

int main(){
    int tab[13], wybrane[6];
    int n, polowa, suma_cal, cel, suma, i, j, znaleziono;
    suma_cal = 0;
    znaleziono = 0;
    if(scanf("%d", &n) != 1 || n < 2 || n > 12 || n % 2 != 0){
        printf("Bledne dane\n");
        return 1;
    }
    for(i = 1; i <= n; i++){
        if(scanf("%d", &tab[i]) != 1 || tab[i] < 1 || tab[i] > 30){
            printf("Bledne dane\n");
            return 1;
        }
        suma_cal += tab[i];
    }
    if(suma_cal % 2 != 0){
        printf("brak\n");
        return 0;
    }
    polowa = n / 2;
    cel = suma_cal / 2;
    for(i = 0; i < polowa; i++)
        wybrane[i] = i + 1;
    while(1){
        suma = 0;
        for(i = 0; i < polowa; i++)
            suma += tab[wybrane[i]];
        if(suma == cel){
            znaleziono = 1;
            break;
        }
        i = polowa - 1;
        while(i > 0 && wybrane[i] == n - polowa + i + 1)
            i--;
        if(i == 0)
            break;
        wybrane[i]++;
        for(j = i + 1; j < polowa; j++)
            wybrane[j] = wybrane[j - 1] + 1;
    }
    if(znaleziono){
        for(i = 0; i < polowa; i++){
            if(i > 0)
                printf(" ");
            printf("%d", wybrane[i]);
        }
        printf("\n");
    }
    else
        printf("brak\n");
    return 0;
}
