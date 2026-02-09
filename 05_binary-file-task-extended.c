#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
    char current_dir[256]; // bufor na sciezke do biezacego katalogu
    char subdir_name[256]; // bufor na nazwę podkatalogu

    // pobierz sciezke do biezacego katalogu
    if (getcwd(current_dir, sizeof(current_dir)) == NULL) {
        perror("getcwd");
        return 1;
    }

    // wyswietl sciezke do biezacego katalogu
    printf("Biezacy katalog: %s\n", current_dir);

    // wczytaj nazwę podkatalogu z klawiatury
    printf("Podaj nazwe podkatalogu: ");
    fgets(subdir_name, sizeof(subdir_name), stdin);
    subdir_name[strcspn(subdir_name, "\n")] = 0; // usun znak nowej linii

    // utworz podkatalog
    char subdir_path[512]; // bufor na pelna sciezke do podkatalogu
    snprintf(subdir_path, sizeof(subdir_path), "%s/%s", current_dir, subdir_name);
    if (mkdir(subdir_path, 0755) == -1) {
        perror("mkdir");
        return 1;
    }

    printf("Podkatalog '%s' utworzony w katalogu '%s'\n", subdir_name, current_dir);

    return 0;
}