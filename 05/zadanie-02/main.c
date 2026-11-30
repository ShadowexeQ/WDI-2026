#include <stdio.h>
void int_na_char(int liczba, char *ciag){
    int i,j,start;
    char temp;
    i=0;
    start = 0;
    if(liczba == 0){
        ciag[0] = '0';
        ciag[1] = '\0';
        return;
    }
    if(liczba<0){
        ciag[0] = '-';
        start=1;
        i++;
        liczba*=-1;
    }
    while(liczba){
        ciag[i++] = (liczba%10)+'0';
        liczba/= 10;
    }
    ciag[i] = '\0';
    j=i-1;
    i= start;
    while(i<j){
        temp = ciag[i];
        ciag[i] = ciag[j];
        ciag[j] = temp;
        i++;
        j--;
    }
}
int main(){
    int liczba;
    char ciag[100];
    printf("Podaj liczbe: ");
    scanf("%d", &liczba);
    int_na_char(liczba, ciag);
    printf("Wynik %s", ciag);
    return 0;
}
