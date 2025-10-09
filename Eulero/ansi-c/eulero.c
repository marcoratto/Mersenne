#include <stdio.h>
#include <stdlib.h>
#include <mpfr.h>
#include <time.h>

/*
 * Calcolo di e usando la serie:
 * e = 1 + 1/1! + 1/2! + 1/3! + ...
 */

void compute_e(mpfr_t result, unsigned long digits) {
    mpfr_t term, epsilon;
    mpfr_init2(term, digits * 4);
    mpfr_init2(epsilon, digits * 4);

    mpfr_set_ui(result, 1, MPFR_RNDN); // e = 1
    mpfr_set_ui(term, 1, MPFR_RNDN);   // term = 1

    mpfr_set_ui(epsilon, 1, MPFR_RNDN);
    mpfr_div_2ui(epsilon, epsilon, digits * 3, MPFR_RNDN); // epsilon ≈ 10^-digits

    unsigned long n = 1;
    while (1) {
        mpfr_div_ui(term, term, n, MPFR_RNDN); // term = term / n
        if (mpfr_cmp(term, epsilon) < 0) break; // term < epsilon → stop
        mpfr_add(result, result, term, MPFR_RNDN);
        n++;
    }

    mpfr_clear(term);
    mpfr_clear(epsilon);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: %s <numero_cifre>\n", argv[0]);
        printf("Esempio: %s 50\n", argv[0]);
        return 1;
    }

    unsigned long digits = atol(argv[1]);
    if (digits < 1) {
        printf("Errore: il numero di cifre deve essere almeno 1.\n");
        return 1;
    }

    mpfr_set_default_prec(digits * 4); // precisione in bit

    mpfr_t e;
    mpfr_init2(e, digits * 4);

    clock_t start = clock();
    compute_e(e, digits);
    clock_t end = clock();

    printf("Approssimazione di e (%lu cifre):\n", digits);
    mpfr_out_str(stdout, 10, digits, e, MPFR_RNDN);
    printf("\n");

    printf("\nTempo di calcolo: %.3f secondi\n", (double)(end - start) / CLOCKS_PER_SEC);

    mpfr_clear(e);
    return 0;
}
