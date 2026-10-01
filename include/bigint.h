#ifndef BIGINT_H
#define BIGINT_H

#include <stddef.h>

/*
 * BigInt
 *
 * sign:
 *   1  -> positive
 *   0  -> zero
 *  -1  -> negative
 *
 * digits:
 *   Digits are stored in reverse order.
 *
 * Example:
 *
 * Number: 123456
 *
 * digits = {6, 5, 4, 3, 2, 1}
 */
typedef struct {
    int sign;
    size_t size;
    unsigned char *digits;
} BigInt;

/* Initialization and memory management */
void bigint_init(BigInt *num);
void bigint_free(BigInt *num);

/* Conversion */
int bigint_from_string(BigInt *num, const char *str);
char *bigint_to_string(const BigInt *num);
void bigint_print(const BigInt *num);

/* Utility */
int bigint_is_zero(const BigInt *num);
int bigint_copy(BigInt *dest, const BigInt *src);

/* Comparison */
int bigint_compare(const BigInt *a, const BigInt *b);
int bigint_compare_abs(const BigInt *a, const BigInt *b);

/* Arithmetic */
int bigint_add(BigInt *result,
               const BigInt *a,
               const BigInt *b);

int bigint_subtract(BigInt *result,
                    const BigInt *a,
                    const BigInt *b);

int bigint_multiply(BigInt *result,
                    const BigInt *a,
                    const BigInt *b);

int bigint_divide(BigInt *quotient,
                  BigInt *remainder,
                  const BigInt *dividend,
                  const BigInt *divisor);

int bigint_modulo(BigInt *result,
                  const BigInt *a,
                  const BigInt *b);

/* Other mathematical operations */
int bigint_negate(BigInt *result,
                  const BigInt *a);

int bigint_abs(BigInt *result,
               const BigInt *a);

int bigint_power(BigInt *result,
                 const BigInt *base,
                 unsigned int exponent);

int bigint_factorial(BigInt *result,
                     unsigned int n);

#endif