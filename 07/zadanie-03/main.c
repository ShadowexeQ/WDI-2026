#include <stdio.h>

int main(){
    int wagi[4] = {1, 3, 9, 27};
    int lewa[4], prawa[4];
    int masa, reszta, ile_lewa, ile_prawa, i;
    ile_lewa = 0;
    ile_prawa = 0;
    if(scanf("%d", &masa) != 1 || masa < 1 || masa > 40){
        printf("Liczba poza zakresem\n");
        return 1;
    }
    for(i = 0; i < 4; i++){
        reszta = masa % 3;
        masa = masa / 3;
        if(reszta == 1){
            prawa[ile_prawa] = wagi[i];
            ile_prawa++;
        }
        else if(reszta == 2){
            lewa[ile_lewa] = wagi[i];
            ile_lewa++;
            masa++;
        }
    }
    printf("Lewa: ");
    if(ile_lewa == 0)
        printf("brak");
    else{
        for(i = 0; i < ile_lewa; i++){
            if(i > 0)
                printf(", ");
            printf("%d", lewa[i]);
        }
    }
    printf("\nPrawa: ");
    if(ile_prawa == 0)
        printf("brak");
    else{
        for(i = 0; i < ile_prawa; i++){
            if(i > 0)
                printf(", ");
            printf("%d", prawa[i]);
        }
    }
    printf("\nLiczba odwaznikow: %d\n", ile_lewa + ile_prawa);
    return 0;
}
