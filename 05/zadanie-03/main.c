#include <stdio.h>
void int_na_char(int liczba, char *ciag){
    int i,j;
    char temp;
    i=0;
    if(liczba == 0){
        ciag[0] = '0';
        ciag[1] = '\0';
        return;
    }
    while(liczba){
        ciag[i++] = (liczba%10)+'0';
        liczba/= 10;
    }
    ciag[i] = '\0';
    j=i-1;
    i= 0;
    while(i<j){
        temp = ciag[i];
        ciag[i] = ciag[j];
        ciag[j] = temp;
        i++;
        j--;
    }
}
int warunek_1(int liczba){
    if(liczba>=0 && liczba<=9)
        return 1;
    return 0;
}
int warunek_2(int liczba){
    char ciag[100];
    int iloczyn, i;
    iloczyn = 1;
    if(liczba<0)
        return 0;
    int_na_char(liczba, ciag);
    for(i = 0; ciag[i]!='\0'; i++)
        iloczyn*=ciag[i]-'0';
    if(iloczyn == liczba)
        return 1;
    return 0;
}

int main(){
    int liczba;
    printf("Podaj liczbe: ");
    scanf("%d", &liczba);
    if(warunek_1(liczba) && warunek_2(liczba))
        printf("Liczba spelnia oba warunki");
        else if(warunek_1(liczba) || warunek_2(liczba))
                printf("Liczba spelnia tylko jeden warunek");
            else
                printf("Liczba nie spelnia zadnego warunku");
    return 0;
}
