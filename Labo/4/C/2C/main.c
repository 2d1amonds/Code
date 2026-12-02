#include "totient.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("uzycie: ./program [liczba ... liczba]\n");
        return 1;
    }

    int ile = argc - 1;
    unsigned *liczby = malloc(ile * sizeof *liczby);
    if (!liczby) {
        printf("brak pamieci\n");
        return 1;
    }

    for (int i = 0; i < ile; i++) {
        char *end;
        long long liczba = strtoll(argv[i + 1], &end, 10);
        if (end == argv[i + 1] || *end != '\0') {
            printf("argument musi byc liczba\n");
            free(liczby);
            return 1;
        }
        if (liczba < 1 || liczba > UINT_MAX) {
            printf("liczba musi byc >= 1\n");
            free(liczby);
            return 1;
        }
        liczby[i] = liczba;
    }

    for (int i = 0; i < ile; i++) {
        printf("totient(%u) = %u\n", liczby[i], Totient(liczby[i]));
    }

    free(liczby);
    return 0;
}

// gcc -Wextra -pedantic -std=c11 main.c totient.c -o program
// ./program liczba ... liczba