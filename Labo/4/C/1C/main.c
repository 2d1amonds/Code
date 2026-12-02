#include "prime.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(int argc, char *argv[]) {
    if (argc != 3 || 
        (strcmp(argv[1], "pn") != 0 &&
        strcmp(argv[1], "pr") != 0 &&
        strcmp(argv[1], "ip") != 0)) {
        printf("uzycie: ./program {pn|pr|ip} liczba\n");
        return 1;
    }
    char *end;
    long long wartosc = strtoll(argv[2], &end, 10);
    if ( *end != '\0' || end == argv[2]) {
        printf("argument musi byc liczba\n");
        return 1;
    }
    if (wartosc < 0 || wartosc > UINT_MAX) {
        printf("liczba musi byc >= 0 i <= %u\n", UINT_MAX);
        return 1;
    }
    unsigned liczba = (unsigned)wartosc;

    if (strcmp(argv[1], "pn") == 0) {
        unsigned wynik = PrimeNumbers(liczba);
        if (wynik == UINT_MAX) {
            printf("wynik poza zakresem\n");
            return 1;
        }
        printf("%u\n", wynik);
    } else if (strcmp(argv[1], "pr") == 0) {
        if (liczba < 1) {
            printf("n musi byc >= 1\n");
            return 1;
        }
        unsigned wynik = Prime(liczba);
        if (wynik == UINT_MAX) {
            printf("wynik poza zakresem\n");
            return 1;
        }
        printf("%u\n", wynik);
    } else {
        printf("%s\n", IsPrime(liczba) ? "True" : "False");
    }
    
    return 0;
}

// gcc -Wextra -pedantic -std=c11 main.c prime.c -o program
// ./program komenda liczba