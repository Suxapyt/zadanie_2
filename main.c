#include <stdio.h>
#include <string.h>

int overKod(char kod[]) {
    if (strlen(kod) != 14) {
        return 0;
    }

    int suma = 0;

    for (int i = 0; i < 13; i++) {
        if (kod[i] < '0' || kod[i] > '9') {
            return 0;
        }

        int cislica = kod[i] - '0';
        int pozicia = i + 1;

        if (pozicia % 2 == 0) {
            suma += cislica;
        } else {
            int nasobok = cislica * 2;
            if (nasobok >= 10) {
                nasobok -= 9;
            }
            suma += nasobok;
        }
    }

    int zvysok = suma % 10;
    int kontrolny = (zvysok == 0) ? 0 : 10 - zvysok;

    if (kod[13] < '0' || kod[13] > '9') {
        return 0;
    }

    return kontrolny == (kod[13] - '0');
}

int spracujSubor() {
    FILE *f = fopen("kodyB4.txt", "r");
    char riadok[100];
    int pocet = 0;

    if (f == NULL) {
        printf("Ne podarilo sa otvorit subor kodyB4.txt.\n");
        return 0;
    }

    while (fgets(riadok, sizeof(riadok), f)) {
        riadok[strcspn(riadok, "\n")] = '\0';

        if (strlen(riadok) == 0) {
            continue;
        }

        if (overKod(riadok)) {
            printf("%s - OK\n", riadok);
            pocet++;
        } else {
            printf("%s - FAIL\n", riadok);
        }
    }

    fclose(f);

    printf("Pocet validnych kodov v kodyB4.txt: %d\n", pocet);

    return pocet;
}

int main() {
    int celkovo = spracujSubor();
    printf("Celkovo validnych kodov: %d\n", celkovo);
    return 0;
}
