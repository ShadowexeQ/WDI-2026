#include <stdio.h>
#include <ctype.h>
int policz_samogloski(char *slowo){
    int i, licznik;
    char temp;
    licznik = 0;
    
    for(i = 0; slowo[i]!='\0'; i++){
        temp = tolower(slowo[i]);
        if(temp == 'a' || temp == 'e' || temp == 'i' || temp == 'o' || temp == 'u' || temp == 'y')
            licznik++;
    }
    return licznik;
}
int main(){
    char slowo[21];
    printf("Podaj slowo: ");
    scanf("%20s", slowo);
    printf("Wynik: %d", policz_samogloski(slowo));
    return 0;
}
