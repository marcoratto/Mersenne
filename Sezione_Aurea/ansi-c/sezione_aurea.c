#include <stdio.h>
#include <stdlib.h>
#include <gmp.h>
#include <mpfr.h>

// φ = (1 + √5) / 2

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <numero_cifre_decimali>\n", argv[0]);
        return 1;
    }

    int cifre = atoi(argv[1]);
    if (cifre <= 0) {
        fprintf(stderr, "Errore: il numero di cifre deve essere positivo.\n");
        return 1;
    }

    // Imposta la precisione in bit (≈ cifre * log2(10))
    mpfr_prec_t prec = (mpfr_prec_t)(cifre * 3.32192809488736) + 10;

    mpfr_t uno, cinque, sqrt5, phi;
    mpfr_init2(uno, prec);
    mpfr_init2(cinque, prec);
    mpfr_init2(sqrt5, prec);
    mpfr_init2(phi, prec);

    // uno = 1.0
    mpfr_set_ui(uno, 1, MPFR_RNDN);
    // cinque = 5.0
    mpfr_set_ui(cinque, 5, MPFR_RNDN);

    // sqrt5 = sqrt(5)
    mpfr_sqrt(sqrt5, cinque, MPFR_RNDN);

    // phi = (1 + sqrt(5)) / 2
    mpfr_add(phi, uno, sqrt5, MPFR_RNDN);
    mpfr_div_ui(phi, phi, 2, MPFR_RNDN);

    // Stampa con il numero di cifre richieste
    printf("Sezione Aurea (φ) a %d cifre decimali:\n", cifre);
    mpfr_printf("%.*Rf\n", cifre, phi);

    // Libera la memoria
    mpfr_clears(uno, cinque, sqrt5, phi, (mpfr_ptr) 0);
    return 0;
}
