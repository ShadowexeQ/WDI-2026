#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_P 20
#define MAX_D 4
#define MAX_W_D 5
#define MAX_M 6
#define MAX_T 40
#define MAX_POWOD 100
typedef enum {TRAMPKARZ, JUNIOR, SENIOR} Kategoria;
typedef enum {ZAPLANOWANY, ROZEGRANY, ODWOLANY} Stan;
typedef enum {WYGRANA, PRZEGRANA, REMIS} Rezultat;
typedef struct pilkarz {
    char imie[MAX_T];
    char nazwisko[MAX_T];
    int wiek;
    Kategoria kat;
    int id_druzyny;
} Pilkarz;
typedef struct druzyna {
    char nazwa[MAX_T];
    Kategoria kat;
    int pilkarze[MAX_W_D];
    int ile;
} Druzyna;
typedef union {
    struct {
        int gole1;
        int gole2;
    } wynik;
    char powod[MAX_POWOD];
} DaneMeczu;
typedef struct mecz {
    int d1;
    int d2;
    Stan stan;
    DaneMeczu dane;
} Mecz;
typedef struct liga {
    int aktywna;
    Kategoria kat;
    int druzyny[MAX_D];
    int ileD;
    Mecz mecze[MAX_M];
    int ileM;
} Liga;
const char *nazwa_kat(Kategoria k){
    if(k == TRAMPKARZ) return "TRAMPKARZ";
    if(k == JUNIOR) return "JUNIOR";
    return "SENIOR";
}
const char *nazwa_stanu(Stan s){
    if(s == ZAPLANOWANY) return "ZAPLANOWANY";
    if(s == ROZEGRANY) return "ROZEGRANY";
    return "ODWOLANY";
}
const char *nazwa_rezultatu(Rezultat r){
    if(r == WYGRANA) return "WYGRANA";
    if(r == PRZEGRANA) return "PRZEGRANA";
    return "REMIS";
}
int ustal_kat(int wiek, Kategoria *kat){
    if(wiek >= 10 && wiek <= 14){
        *kat = TRAMPKARZ;
        return 0;
    }
    if(wiek >= 15 && wiek <= 18){
        *kat = JUNIOR;
        return 0;
    }
    if(wiek >= 19){
        *kat = SENIOR;
        return 0;
    }
    return -1;
}
Rezultat daj_rezultat(int g1, int g2){
    if(g1 > g2) return WYGRANA;
    if(g1 < g2) return PRZEGRANA;
    return REMIS;
}
int wybierz_kat(Kategoria *kat){
    int w;
    printf("Kategoria (1-TRAMPKARZ, 2-JUNIOR, 3-SENIOR): ");
    scanf("%d", &w);
    if(w == 1) *kat = TRAMPKARZ;
    else if(w == 2) *kat = JUNIOR;
    else if(w == 3) *kat = SENIOR;
    else return -1;
    return 0;
}
void wyswietl_pilkarzy(Pilkarz p[], int ileP, Druzyna d[]){
    int i;
    if(ileP == 0){
        printf("Brak pilkarzy.\n");
        return;
    }
    for(i = 0; i<ileP; i++)
        printf("%d. %s %s (%d lat, %s) - druzyna: %s\n",
            i + 1, p[i].imie, p[i].nazwisko, p[i].wiek, nazwa_kat(p[i].kat),
            (p[i].id_druzyny == -1) ? "brak" : d[p[i].id_druzyny].nazwa);
}
void dodaj_pilkarza(Pilkarz p[], int *ileP){
    if(*ileP >= MAX_P){
        printf("Osiagnieto limit pilkarzy!\n");
        return;
    }
    printf("Imie: ");
    scanf("%39s", p[*ileP].imie);
    printf("Nazwisko: ");
    scanf("%39s", p[*ileP].nazwisko);
    printf("Wiek (min 10): ");
    scanf("%d", &p[*ileP].wiek);
    if(ustal_kat(p[*ileP].wiek, &p[*ileP].kat) != 0){
        printf("Niepoprawny wiek!\n");
        return;
    }
    p[*ileP].id_druzyny = -1;
    (*ileP)++;
}
void edytuj_pilkarza(Pilkarz p[], int ileP, Druzyna d[]){
    int nr, wiek;
    char imie[MAX_T], nazwisko[MAX_T];
    Kategoria kat;
    if(ileP == 0){
        printf("Brak pilkarzy.\n");
        return;
    }
    wyswietl_pilkarzy(p, ileP, d);
    printf("Podaj numer pilkarza do edycji: ");
    scanf("%d", &nr);
    nr--;
    if(nr < 0 || nr >= ileP){
        printf("Niepoprawny numer!\n");
        return;
    }
    printf("Nowe imie: ");
    scanf("%39s", imie);
    printf("Nowe nazwisko: ");
    scanf("%39s", nazwisko);
    printf("Nowy wiek (min 10): ");
    scanf("%d", &wiek);
    if(ustal_kat(wiek, &kat) != 0){
        printf("Niepoprawny wiek!\n");
        return;
    }
    if(p[nr].id_druzyny != -1 && kat != p[nr].kat){
        printf("Nie mozna zmienic kategorii pilkarza w druzynie!\n");
        return;
    }
    strcpy(p[nr].imie, imie);
    strcpy(p[nr].nazwisko, nazwisko);
    p[nr].wiek = wiek;
    p[nr].kat = kat;
}
void usun_pilkarza(Pilkarz p[], int *ileP, Druzyna d[], int ileD){
    int nr, i, j;
    if(*ileP == 0){
        printf("Brak pilkarzy.\n");
        return;
    }
    wyswietl_pilkarzy(p, *ileP, d);
    printf("Podaj numer pilkarza do usuniecia: ");
    scanf("%d", &nr);
    nr--;
    if(nr < 0 || nr >= *ileP){
        printf("Niepoprawny numer!\n");
        return;
    }
    if(p[nr].id_druzyny != -1){
        printf("Pilkarz nalezy do druzyny! Najpierw usun go z druzyny.\n");
        return;
    }
    for(i = nr; i<*ileP - 1; i++)
        p[i] = p[i + 1];
    (*ileP)--;
    for(i = 0; i<ileD; i++)
        for(j = 0; j<d[i].ile; j++)
            if(d[i].pilkarze[j] > nr)
                d[i].pilkarze[j]--;
}
void wyswietl_druzyny(Druzyna d[], int ileD, Pilkarz p[]){
    int i, j, idx;
    if(ileD == 0){
        printf("Brak druzyn.\n");
        return;
    }
    for(i = 0; i<ileD; i++){
        printf("%d. %s (%s) [%d/%d]:\n", i + 1, d[i].nazwa, nazwa_kat(d[i].kat), d[i].ile, MAX_W_D);
        for(j = 0; j<d[i].ile; j++){
            idx = d[i].pilkarze[j];
            printf("   [%d] %s %s (%d lat)\n", idx + 1, p[idx].imie, p[idx].nazwisko, p[idx].wiek);
        }
    }
}
void dodaj_druzyne(Druzyna d[], int *ileD){
    if(*ileD >= MAX_D){
        printf("Osiagnieto limit druzyn!\n");
        return;
    }
    printf("Nazwa druzyny: ");
    scanf(" %39[^\n]", d[*ileD].nazwa);
    if(wybierz_kat(&d[*ileD].kat) != 0){
        printf("Niepoprawna kategoria!\n");
        return;
    }
    d[*ileD].ile = 0;
    (*ileD)++;
}
void dopisz_do_druzyny(Druzyna d[], int ileD, Pilkarz p[], int ileP){
    int nrD, nrP;
    if(ileD == 0 || ileP == 0){
        printf("Brak druzyn lub pilkarzy.\n");
        return;
    }
    wyswietl_druzyny(d, ileD, p);
    printf("Numer druzyny: ");
    scanf("%d", &nrD);
    nrD--;
    if(nrD < 0 || nrD >= ileD){
        printf("Niepoprawny numer druzyny!\n");
        return;
    }
    if(d[nrD].ile >= MAX_W_D){
        printf("Druzyna jest pelna!\n");
        return;
    }
    wyswietl_pilkarzy(p, ileP, d);
    printf("Numer pilkarza: ");
    scanf("%d", &nrP);
    nrP--;
    if(nrP < 0 || nrP >= ileP){
        printf("Niepoprawny numer pilkarza!\n");
        return;
    }
    if(p[nrP].id_druzyny != -1){
        printf("Pilkarz ma juz druzyne!\n");
        return;
    }
    if(p[nrP].kat != d[nrD].kat){
        printf("Niezgodna kategoria wiekowa!\n");
        return;
    }
    d[nrD].pilkarze[d[nrD].ile] = nrP;
    d[nrD].ile++;
    p[nrP].id_druzyny = nrD;
}
void usun_z_druzyny(Druzyna d[], int ileD, Pilkarz p[]){
    int nrD, nrP, i, poz = -1;
    if(ileD == 0){
        printf("Brak druzyn.\n");
        return;
    }
    wyswietl_druzyny(d, ileD, p);
    printf("Numer druzyny: ");
    scanf("%d", &nrD);
    nrD--;
    if(nrD < 0 || nrD >= ileD || d[nrD].ile == 0){
        printf("Niepoprawna druzyna lub pusty sklad!\n");
        return;
    }
    printf("Numer pilkarza (z nawiasu []) do usuniecia: ");
    scanf("%d", &nrP);
    nrP--;
    for(i = 0; i<d[nrD].ile; i++)
        if(d[nrD].pilkarze[i] == nrP){
            poz = i;
            break;
        }
    if(poz == -1){
        printf("Nie ma takiego pilkarza w tej druzynie!\n");
        return;
    }
    for(i = poz; i<d[nrD].ile - 1; i++)
        d[nrD].pilkarze[i] = d[nrD].pilkarze[i + 1];
    d[nrD].ile--;
    p[nrP].id_druzyny = -1;
}
void utworz_lige(Liga *l, Druzyna d[], int ileD){
    int i;
    Kategoria kat;
    if(ileD == 0){
        printf("Najpierw dodaj druzyny!\n");
        return;
    }
    if(wybierz_kat(&kat) != 0){
        printf("Niepoprawna kategoria!\n");
        return;
    }
    l->aktywna = 1;
    l->kat = kat;
    l->ileD = 0;
    l->ileM = 0;
    for(i = 0; i<ileD; i++)
        if(d[i].kat == kat && l->ileD < MAX_D){
            l->druzyny[l->ileD] = i;
            l->ileD++;
        }
    printf("Utworzono lige %s. Druzyn w lidze: %d\n", nazwa_kat(kat), l->ileD);
}
void generuj_mecze(Liga *l){
    int i, j;
    Mecz tmp;
    if(!l->aktywna || l->ileD < 2){
        printf("Brak ligi lub za malo druzyn (min 2)!\n");
        return;
    }
    l->ileM = 0;
    for(i = 0; i<l->ileD; i++)
        for(j = i + 1; j<l->ileD; j++)
            if(l->ileM < MAX_M){
                l->mecze[l->ileM].d1 = l->druzyny[i];
                l->mecze[l->ileM].d2 = l->druzyny[j];
                l->mecze[l->ileM].stan = ZAPLANOWANY;
                l->ileM++;
            }
    for(i = l->ileM - 1; i>0; i--){
        j = rand() % (i + 1);
        tmp = l->mecze[i];
        l->mecze[i] = l->mecze[j];
        l->mecze[j] = tmp;
    }
    printf("Wylosowano %d meczow.\n", l->ileM);
}
void dodaj_mecz(Liga *l, Druzyna d[], int ileD, Pilkarz p[]){
    int d1, d2;
    if(ileD < 2 || l->ileM >= MAX_M){
        printf("Za malo druzyn lub limit meczow!\n");
        return;
    }
    wyswietl_druzyny(d, ileD, p);
    printf("Numer 1. druzyny: ");
    scanf("%d", &d1);
    printf("Numer 2. druzyny: ");
    scanf("%d", &d2);
    d1--;
    d2--;
    if(d1 < 0 || d1 >= ileD || d2 < 0 || d2 >= ileD || d1 == d2){
        printf("Niepoprawne druzyny!\n");
        return;
    }
    if(d[d1].kat != d[d2].kat){
        printf("Rozne kategorie wiekowe!\n");
        return;
    }
    if(l->aktywna && d[d1].kat != l->kat){
        printf("Druzyny nie pasuja do kategorii ligi!\n");
        return;
    }
    l->mecze[l->ileM].d1 = d1;
    l->mecze[l->ileM].d2 = d2;
    l->mecze[l->ileM].stan = ZAPLANOWANY;
    l->ileM++;
}
void wyswietl_terminarz(Liga *l, Druzyna d[]){
    int i;
    Rezultat rez;
    if(l->aktywna)
        printf("Liga: %s (druzyn: %d)\n", nazwa_kat(l->kat), l->ileD);
    if(l->ileM == 0){
        printf("Brak meczow.\n");
        return;
    }
    for(i = 0; i<l->ileM; i++){
        printf("%d. %s vs %s | %s", i + 1, d[l->mecze[i].d1].nazwa, d[l->mecze[i].d2].nazwa, nazwa_stanu(l->mecze[i].stan));
        if(l->mecze[i].stan == ROZEGRANY){
            rez = daj_rezultat(l->mecze[i].dane.wynik.gole1, l->mecze[i].dane.wynik.gole2);
            printf(" | %d:%d (%s)\n", l->mecze[i].dane.wynik.gole1, l->mecze[i].dane.wynik.gole2, nazwa_rezultatu(rez));
        }
        else if(l->mecze[i].stan == ODWOLANY)
            printf(" | Powod: %s\n", l->mecze[i].dane.powod);
        else
            printf("\n");
    }
}
void rozegraj_mecz(Liga *l, Druzyna d[]){
    int nr, g1, g2;
    Rezultat rez;
    if(l->ileM == 0){
        printf("Brak meczow.\n");
        return;
    }
    wyswietl_terminarz(l, d);
    printf("Numer meczu: ");
    scanf("%d", &nr);
    nr--;
    if(nr < 0 || nr >= l->ileM || l->mecze[nr].stan != ZAPLANOWANY){
        printf("Niepoprawny mecz lub juz zakonczony!\n");
        return;
    }
    printf("Gole %s: ", d[l->mecze[nr].d1].nazwa);
    scanf("%d", &g1);
    printf("Gole %s: ", d[l->mecze[nr].d2].nazwa);
    scanf("%d", &g2);
    if(g1 < 0 || g2 < 0){
        printf("Niepoprawny wynik!\n");
        return;
    }
    l->mecze[nr].stan = ROZEGRANY;
    l->mecze[nr].dane.wynik.gole1 = g1;
    l->mecze[nr].dane.wynik.gole2 = g2;
    rez = daj_rezultat(g1, g2);
    printf("Rezultat 1. druzyny: %s\n", nazwa_rezultatu(rez));
}
void odwolaj_mecz(Liga *l, Druzyna d[]){
    int nr;
    if(l->ileM == 0){
        printf("Brak meczow.\n");
        return;
    }
    wyswietl_terminarz(l, d);
    printf("Numer meczu: ");
    scanf("%d", &nr);
    nr--;
    if(nr < 0 || nr >= l->ileM || l->mecze[nr].stan != ZAPLANOWANY){
        printf("Niepoprawny mecz lub juz zakonczony!\n");
        return;
    }
    printf("Powod odwolania: ");
    scanf(" %99[^\n]", l->mecze[nr].dane.powod);
    l->mecze[nr].stan = ODWOLANY;
}
void dane_startowe(Pilkarz p[], int *ileP, Druzyna d[], int *ileD, Liga *l){
    strcpy(p[0].imie, "Jan");
    strcpy(p[0].nazwisko, "Kowalski");
    p[0].wiek = 17;
    ustal_kat(p[0].wiek, &p[0].kat);
    p[0].id_druzyny = -1;
    *ileP = 1;
    strcpy(d[0].nazwa, "Orly");
    d[0].kat = JUNIOR;
    d[0].ile = 0;
    strcpy(d[1].nazwa, "Wilki");
    d[1].kat = JUNIOR;
    d[1].ile = 0;
    *ileD = 2;
    l->mecze[0].d1 = 0;
    l->mecze[0].d2 = 1;
    l->mecze[0].stan = ROZEGRANY;
    l->mecze[0].dane.wynik.gole1 = 2;
    l->mecze[0].dane.wynik.gole2 = 1;
    l->mecze[1].d1 = 0;
    l->mecze[1].d2 = 1;
    l->mecze[1].stan = ODWOLANY;
    strcpy(l->mecze[1].dane.powod, "Ulewa");
    l->ileM = 2;
    printf("--- Dane startowe (etap 1 i 2) ---\n");
    wyswietl_pilkarzy(p, *ileP, d);
    wyswietl_druzyny(d, *ileD, p);
    wyswietl_terminarz(l, d);
}
int main(){
    Pilkarz pilkarze[MAX_P];
    Druzyna druzyny[MAX_D];
    Liga liga;
    int ileP = 0, ileD = 0, opcja;
    srand((unsigned)time(NULL));
    liga.aktywna = 0;
    liga.ileD = 0;
    liga.ileM = 0;
    dane_startowe(pilkarze, &ileP, druzyny, &ileD, &liga);
    while(1){
        printf("\nWybierz opcje:\n");
        printf("1. Dodaj pilkarza\n");
        printf("2. Edytuj pilkarza\n");
        printf("3. Usun pilkarza\n");
        printf("4. Wyswietl pilkarzy\n");
        printf("5. Dodaj druzyne\n");
        printf("6. Dopisz pilkarza do druzyny\n");
        printf("7. Usun pilkarza z druzyny\n");
        printf("8. Wyswietl druzyny\n");
        printf("9. Utworz lige\n");
        printf("10. Wygeneruj mecze ligi\n");
        printf("11. Dodaj mecz recznie\n");
        printf("12. Wpisz wynik meczu\n");
        printf("13. Odwolaj mecz\n");
        printf("14. Wyswietl terminarz\n");
        printf("Inna liczba - wyjscie\n");
        scanf("%d", &opcja);
        switch(opcja){
            case 1:
            dodaj_pilkarza(pilkarze, &ileP);
            break;
            case 2:
            edytuj_pilkarza(pilkarze, ileP, druzyny);
            break;
            case 3:
            usun_pilkarza(pilkarze, &ileP, druzyny, ileD);
            break;
            case 4:
            wyswietl_pilkarzy(pilkarze, ileP, druzyny);
            break;
            case 5:
            dodaj_druzyne(druzyny, &ileD);
            break;
            case 6:
            dopisz_do_druzyny(druzyny, ileD, pilkarze, ileP);
            break;
            case 7:
            usun_z_druzyny(druzyny, ileD, pilkarze);
            break;
            case 8:
            wyswietl_druzyny(druzyny, ileD, pilkarze);
            break;
            case 9:
            utworz_lige(&liga, druzyny, ileD);
            break;
            case 10:
            generuj_mecze(&liga);
            break;
            case 11:
            dodaj_mecz(&liga, druzyny, ileD, pilkarze);
            break;
            case 12:
            rozegraj_mecz(&liga, druzyny);
            break;
            case 13:
            odwolaj_mecz(&liga, druzyny);
            break;
            case 14:
            wyswietl_terminarz(&liga, druzyny);
            break;
            default: return 0;
        }
    }
    return 0;
}
