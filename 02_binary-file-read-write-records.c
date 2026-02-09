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

void sortujRekordy(Rekord *rekordy, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (rekordy[j].liczba > rekordy[j + 1].liczba) {
                Rekord temp = rekordy[j];
                rekordy[j] = rekordy[j + 1];
                rekordy[j + 1] = temp;
            }
        }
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
    char nazwa_pliku_we[256], nazwa_pliku_wy[256];
    int n;
    Rekord *rekordy;

    printf("Podaj nazwe pliku wejsciowego: ");
    scanf("%255s", nazwa_pliku_we);
    printf("Podaj nazwe pliku wyjsciowego: ");
    scanf("%255s", nazwa_pliku_wy);

    wczytajRekordy(nazwa_pliku_we, &rekordy, &n);
    sortujRekordy(rekordy, n);
    zapiszRekordy(nazwa_pliku_wy, rekordy, n);
    wyswietlRekordy(nazwa_pliku_wy, n);

    free(rekordy);

    return 0;
}