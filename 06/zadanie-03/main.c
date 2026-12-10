#include <stdio.h>
#include <stdlib.h>

#define MIN_WSP (-1000)
#define MAX_WSP 1000

typedef struct {
    int x;
    int y;
} Punkt;
int odleglosc_miejska(Punkt a, Punkt b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}
int wczytaj_punkt(Punkt *p) {
    if (scanf("%d %d", &p->x, &p->y) != 2)
        return 0;
    if (p->x < MIN_WSP || p->x > MAX_WSP || p->y < MIN_WSP || p->y > MAX_WSP)
        return 0;
    return 1;
}
int main(void) {
    Punkt p1, p2;
    printf("Podaj 1. punkt (x y z zakresu [-1000, 1000]): ");
    if (!wczytaj_punkt(&p1)) {
        printf("Bledne dane!\n");
        return 1;
    }
    printf("Podaj 2. punkt (x y z zakresu [-1000, 1000]): ");
    if (!wczytaj_punkt(&p2)) {
        printf("Bledne dane!\n");
        return 1;
    }
    printf("Odleglosc miejska: %d\n", odleglosc_miejska(p1, p2));
    return 0;
}
