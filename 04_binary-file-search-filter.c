#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int liczba;
    char znak;
} Rekord;

void wczytajRekordy(const char *nazwa_pliku, Rekord **rekordy, int *n) {
    FILE *plik = fopen(nazwa_pliku, "rb");
    if (plik == NULL) {
        printf("Nie mozna otworzyc pliku.\n");
        return;
    }

    fseek(plik, 0, SEEK_END);
    *n = ftell(plik) / sizeof(Rekord);
    rewind(plik);

    *rekordy = malloc(*n * sizeof(Rekord));
    if (*rekordy == NULL) {
        printf("Nie mozna zaalokowac pamieci.\n");
        fclose(plik);
        return;
    }

    fread(*rekordy, sizeof(Rekord), *n, plik);
    fclose(plik);
}

void scalRekordy(Rekord *rekordy1, int n1, Rekord *rekordy2, int n2, Rekord *rekordy3, int n3, Rekord *rekordy4, int n4, Rekord **rekordy_wynik, int *n_wynik) {
    *n_wynik = n1 + n2 + n3 + n4;
    *rekordy_wynik = malloc(*n_wynik * sizeof(Rekord));
    if (*rekordy_wynik == NULL) {
        printf("Nie mozna zaalokowac pamieci.\n");
        return;
    }

    int i = 0, j = 0, k = 0, l = 0, m = 0;
    while (i < n1 && j < n2 && k < n3 && l < n4) {
        if (rekordy1[i].liczba <= rekordy2[j].liczba && rekordy1[i].liczba <= rekordy3[k].liczba && rekordy1[i].liczba <= rekordy4[l].liczba) {
            (*rekordy_wynik)[m] = rekordy1[i];
            i++;
        } else if (rekordy2[j].liczba <= rekordy1[i].liczba && rekordy2[j].liczba <= rekordy3[k].liczba && rekordy2[j].liczba <= rekordy4[l].liczba) {
            (*rekordy_wynik)[m] = rekordy2[j];
            j++;
        } else if (rekordy3[k].liczba <= rekordy1[i].liczba && rekordy3[k].liczba <= rekordy2[j].liczba && rekordy3[k].liczba <= rekordy4[l].liczba) {
            (*rekordy_wynik)[m] = rekordy3[k];
            k++;
        } else {
            (*rekordy_wynik)[m] = rekordy4[l];
            l++;
        }
        m++;
    }

    while (i < n1) {
        (*rekordy_wynik)[m] = rekordy1[i];
        i++;
        m++;
    }

    while (j < n2) {
        (*rekordy_wynik)[m] = rekordy2[j];
        j++;
        m++;
    }

    while (k < n3) {
        (*rekordy_wynik)[m] = rekordy3[k];
        k++;
        m++;
    }

    while (l < n4) {
        (*rekordy_wynik)[m] = rekordy4[l];
        l++;
        m++;
    }
}

void zapiszRekordy(const char *nazwa_pliku, Rekord *rekordy, int n) {
    FILE *plik = fopen(nazwa_pliku, "wb");
    if (plik == NULL) {
        printf("Nie mozna otworzyc pliku.\n");
        return;
    }

    fwrite(rekordy, sizeof(Rekord), n, plik);
    fclose(plik);
}

void wyswietlRekordy(const char *nazwa_pliku, int n) {
    FILE *plik = fopen(nazwa_pliku, "rb");
   if (plik == NULL) {
        printf("Nie mozna otworzyc pliku.\n");
        return;
    }

    Rekord *rekordy = malloc(n * sizeof(Rekord));
    if (rekordy == NULL) {
        printf("Nie mozna zaalokowac pamieci.\n");
        fclose(plik);
        return;
    }

    fread(rekordy, sizeof(Rekord), n, plik);
    fclose(plik);

    for (int i = 0; i < n; i++) {
        printf("%d %c\n", rekordy[i].liczba, rekordy[i].znak);
    }

    free(rekordy);
}

int main() {
    char nazwa_pliku_wel[256], nazwa_pliku_we2[256], nazwa_pliku_we3[256], nazwa_pliku_we4[256], nazwa_pliku_wy[256];
    int n1, n2, n3, n4;
    Rekord *rekordy1, *rekordy2, *rekordy3, *rekordy4;
    Rekord *rekordy_wynik;
    int n_wynik;

    printf("Podaj nazwe pliku wel: ");
    scanf("%255s", nazwa_pliku_wel);
    printf("Podaj nazwe pliku we2: ");
    scanf("%255s", nazwa_pliku_we2);
    printf("Podaj nazwe pliku we3: ");
    scanf("%255s", nazwa_pliku_we3);
    printf("Podaj nazwe pliku we4: ");
    scanf("%255s", nazwa_pliku_we4);
    printf("Podaj nazwe pliku wy: ");
    scanf("%255s", nazwa_pliku_wy);

    wczytajRekordy(nazwa_pliku_wel, &rekordy1, &n1);
    wczytajRekordy(nazwa_pliku_we2, &rekordy2, &n2);
    wczytajRekordy(nazwa_pliku_we3, &rekordy3, &n3);
    wczytajRekordy(nazwa_pliku_we4, &rekordy4, &n4);

    scalRekordy(rekordy1, n1, rekordy2, n2, rekordy3, n3, rekordy4, n4, &rekordy_wynik, &n_wynik);

    zapiszRekordy(nazwa_pliku_wy, rekordy_wynik, n_wynik);
    wyswietlRekordy(nazwa_pliku_wy, n_wynik);

    free(rekordy1);
    free(rekordy2);
    free(rekordy3);
    free(rekordy4);
    free(rekordy_wynik);

    return 0;
}
