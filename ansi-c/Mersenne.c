#include <stdio.h>
#include <gmp.h>

int main() {
  unsigned long int exp_value = 136279841;
  mpz_t num;
  mpz_t two;
  mpz_init(num);
  mpz_init(two);
  mpz_set_ui(num, 0);
  mpz_set_ui(two, 2);
  mpz_pow_ui(num, two, exp_value);
  mpz_sub_ui(num, num, 1); /* n = n - 1 */

	mpz_out_str(stdout, 10, num);
	printf ("\n");

}
