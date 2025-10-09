#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <gmp.h>
#include <mpfr.h>

/*
 * Compute pi using the Chudnovsky algorithm with MPFR and GMP.
 * Command line: ./pi_chudnovsky <digits>
 * No accented characters in comments.
 */

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s cifre\n", argv[0]);
        return 1;
    }

    long digits = atol(argv[1]);
    if (digits <= 0) {
        fprintf(stderr, "Numero di cifre deve essere positivo\n");
        return 1;
    }

    /* bits of precision: add a safety margin of 20 digits */
    const double LOG2_10 = 3.32192809488736234787; /* log2(10) */
    mpfr_prec_t prec = (mpfr_prec_t) ceil((digits + 20) * LOG2_10);

    mpfr_t sum, term, pi, sqrtC, C, temp, num, den;
    mpfr_init2(sum, prec);
    mpfr_init2(term, prec);
    mpfr_init2(pi, prec);
    mpfr_init2(sqrtC, prec);
    mpfr_init2(C, prec);
    mpfr_init2(temp, prec);
    mpfr_init2(num, prec);
    mpfr_init2(den, prec);

    mpfr_set_zero(sum, 0);
    mpfr_set_d(term, 1.0, MPFR_RNDN); /* first term = 1 */

    /* Determine number of terms needed: each term gives ~14.181647 digits */
    const double DIGITS_PER_TERM = 14.181647462725477;
    long terms = (long) ceil(digits / DIGITS_PER_TERM) + 1;

    for (long k = 0; k < terms; ++k) {
        /* a_k = 13591409 + 545140134 * k */
        mpfr_set_si(num, 13591409L + 545140134L * k, MPFR_RNDN);

        /* temp = term * a_k */
        mpfr_mul(temp, term, num, MPFR_RNDN);

        /* sum += temp */
        mpfr_add(sum, sum, temp, MPFR_RNDN);

        /* prepare next term: term *= - (6k+1)*(6k+3)*(6k+5) / ((k+1)^3 * 640320^3) */
        long a = 6*k + 1;
        long b = 6*k + 3;
        long c = 6*k + 5;
        long kp1 = k + 1;

        /* num = - (a*b*c) */
        mpfr_set_si(num, (long) a, MPFR_RNDN);
        mpfr_mul_si(num, num, b, MPFR_RNDN);
        mpfr_mul_si(num, num, c, MPFR_RNDN);
        mpfr_neg(num, num, MPFR_RNDN);

        /* den = (kp1^3) * 640320^3 */
        /* compute kp1^3 */
        mpfr_set_si(den, kp1, MPFR_RNDN);
        mpfr_pow_ui(den, den, 3, MPFR_RNDN);
        /* multiply by 640320^3 */
        /* 640320^3 = 262537412640768000 */
        mpfr_mul_si(den, den, 262537412640768000L, MPFR_RNDN);

        /* temp = num / den */
        mpfr_div(temp, num, den, MPFR_RNDN);

        /* term *= temp */
        mpfr_mul(term, term, temp, MPFR_RNDN);
    }

    /* Now compute pi = 426880 * sqrt(10005) / sum */
    mpfr_set_si(temp, 10005L, MPFR_RNDN);
    mpfr_sqrt(sqrtC, temp, MPFR_RNDN);
    mpfr_set_si(C, 426880L, MPFR_RNDN);
    mpfr_mul(C, C, sqrtC, MPFR_RNDN);
    mpfr_div(pi, C, sum, MPFR_RNDN);

    /* Print pi with the requested number of decimal digits.
       mpfr_printf accepts precision for R conversions as the first int argument.
       We will print one digit before decimal point and 'digits' digits after point.
    */
    /* mpfr_printf uses formats like %.*Rf where the precision is the number of
       digits after the decimal point. We pass (int)digits as precision.
    */

    /* Print '3.' plus digits after decimal. Use mpfr_printf directly. */
    mpfr_printf("%.*Rf\n", (int)digits, pi);

    /* clear */
    mpfr_clears(sum, term, pi, sqrtC, C, temp, num, den, (mpfr_ptr) 0);
    return 0;
}
