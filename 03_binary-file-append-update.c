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

void scalRekordy(Rekord *rekordy1, int n1, Rekord *rekordy2, int n2, Rekord **rekordy_wynik, int *n_wynik) {
    *n_wynik = n1 + n2;
    *rekordy_wynik = malloc(*n_wynik * sizeof(Rekord));
    if (*rekordy_wynik == NULL) {
        printf("Nie mozna zaalokowac pamieci.\n");
        return;
    }

    int i = 0, j = 0, k = 0;
    while (i < n1 && j < n2) {
        if (rekordy1[i].liczba < rekordy2[j].liczba) {
            (*rekordy_wynik)[k] = rekordy1[i];
            i++;
        } else {
            (*rekordy_wynik)[k] = rekordy2[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        (*rekordy_wynik)[k] = rekordy1[i];
        i++;
        k++;
    }

    while (j < n2) {
        (*rekordy_wynik)[k] = rekordy2[j];
        j++;
        k++;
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

    Rekord rekord;
    int licznik = 0;
    printf("Liczba\tZnak\n");
    while (fread(&rekord, sizeof(Rekord), 1, plik)) {
        printf("%d\t%c\n", rekord.liczba, rekord.znak);
        if (++licznik % 10 == 0) {
            printf("\n");
        }
    }

    fclose(plik);
}

int main() {
    char nazwa_pliku_wel[256], nazwa_pliku_we2[256], nazwa_pliku_wy[256];
    int n1, n2, n_wynik;
    Rekord *rekordy1, *rekordy2, *rekordy_wynik;

    printf("Podaj nazwe pliku wel: ");
    scanf("%255s", nazwa_pliku_wel);
    printf("Podaj nazwe pliku we2: ");
    scanf("%255s", nazwa_pliku_we2);
    printf("Podaj nazwe pliku wy: ");
    scanf("%255s", nazwa_pliku_wy);

    wczytajRekordy(nazwa_pliku_wel, &rekordy1, &n1);
    wczytajRekordy(nazwa_pliku_we2, &rekordy2, &n2);
    scalRekordy(rekordy1, n1, rekordy2, n2, &rekordy_wynik, &n_wynik);
    zapiszRekordy(nazwa_pliku_wy, rekordy_wynik, n_wynik);
    wyswietlRekordy(nazwa_pliku_wy, n_wynik);

    free(rekordy1);
    free(rekordy2);
    free(rekordy_wynik);

    return 0;
}
