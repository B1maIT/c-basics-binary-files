#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int liczba;
    char znak;
} Rekord;

void zapiszRekordy(const char *nazwa_pliku, int n) {
    FILE *plik = fopen(nazwa_pliku, "wb");
    if (plik == NULL) {
        printf("Nie mozna otworzyc pliku.\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        Rekord rekord;
        rekord.liczba = i;
        rekord.znak = 'A' + (char)(i % 26);
        fwrite(&rekord, sizeof(Rekord), 1, plik);
    }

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
    while (fread(&rekord, sizeof(Rekord), 1, plik)) {
        printf("%d %c\n", rekord.liczba, rekord.znak);
        if (++licznik % 10 == 0) {
            printf("---- Strona %d ----\n", licznik / 10);
        }
    }

    fclose(plik);
}

int main() {
    char nazwa_pliku[256];
    int n;

    printf("Podaj nazwe pliku: ");
    scanf("%255s", nazwa_pliku);
    printf("Podaj ilosc rekordow: ");
    scanf("%d", &n);

    zapiszRekordy(nazwa_pliku, n);
    wyswietlRekordy(nazwa_pliku, n);

    return 0;
}
