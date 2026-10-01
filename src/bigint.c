#include "bigint.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ---------- Internal helpers ---------- */

static void trim(BigInt *n)
{
    while (n->size > 1 && n->digits[n->size - 1] == 0)
        n->size--;

    if (n->size == 1 && n->digits[0] == 0)
        n->sign = 0;
}

static int set_zero(BigInt *n)
{
    free(n->digits);
    n->digits = malloc(1);
    if (!n->digits) return 0;

    n->digits[0] = 0;
    n->size = 1;
    n->sign = 0;
    return 1;
}

static int add_abs(BigInt *r, const BigInt *a, const BigInt *b)
{
    size_t n = (a->size > b->size ? a->size : b->size) + 1;
    unsigned char *d = calloc(n, 1);
    size_t i;
    int carry = 0;

    if (!d) return 0;

    for (i = 0; i < n - 1; i++) {
        int x = i < a->size ? a->digits[i] : 0;
        int y = i < b->size ? b->digits[i] : 0;
        int sum = x + y + carry;

        d[i] = sum % 10;
        carry = sum / 10;
    }

    d[n - 1] = carry;
    free(r->digits);
    r->digits = d;
    r->size = n;
    r->sign = 1;
    trim(r);
    return 1;
}

static int sub_abs(BigInt *r, const BigInt *a, const BigInt *b)
{
    unsigned char *d = calloc(a->size, 1);
    int borrow = 0;
    size_t i;

    if (!d) return 0;

    for (i = 0; i < a->size; i++) {
        int x = a->digits[i] - borrow;
        int y = i < b->size ? b->digits[i] : 0;

        if (x < y) {
            x += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        d[i] = x - y;
    }

    free(r->digits);
    r->digits = d;
    r->size = a->size;
    r->sign = 1;
    trim(r);
    return 1;
}

static int multiply_abs(BigInt *r, const BigInt *a, const BigInt *b)
{
    size_t i, j, n = a->size + b->size;
    unsigned char *d = calloc(n, 1);

    if (!d) return 0;

    for (i = 0; i < a->size; i++) {
        int carry = 0;

        for (j = 0; j < b->size; j++) {
            int v = d[i + j] + a->digits[i] * b->digits[j] + carry;
            d[i + j] = v % 10;
            carry = v / 10;
        }

        j = i + b->size;
        while (carry) {
            int v = d[j] + carry;
            d[j] = v % 10;
            carry = v / 10;
            j++;
        }
    }

    free(r->digits);
    r->digits = d;
    r->size = n;
    r->sign = 1;
    trim(r);
    return 1;
}

static int shift_add_digit(BigInt *n, int digit)
{
    BigInt ten, d, temp;

    bigint_init(&ten);
    bigint_init(&d);
    bigint_init(&temp);

    if (!bigint_from_string(&ten, "10"))
        goto fail;

    d.sign = 1;
    d.size = 1;
    d.digits = malloc(1);

    if (!d.digits)
        goto fail;

    d.digits[0] = (unsigned char)digit;

    if (!bigint_multiply(&temp, n, &ten) ||
        !bigint_add(n, &temp, &d))
        goto fail;

    bigint_free(&ten);
    bigint_free(&d);
    bigint_free(&temp);
    return 1;

fail:
    bigint_free(&ten);
    bigint_free(&d);
    bigint_free(&temp);
    return 0;
}

/* ---------- Initialization ---------- */

void bigint_init(BigInt *num)
{
    num->sign = 0;
    num->size = 1;
    num->digits = malloc(1);

    if (num->digits)
        num->digits[0] = 0;
}

void bigint_free(BigInt *num)
{
    free(num->digits);
    num->digits = NULL;
    num->size = 0;
    num->sign = 0;
}

/* ---------- Conversion ---------- */

int bigint_from_string(BigInt *num, const char *str)
{
    size_t i = 0, start, len;
    int sign = 1;
    unsigned char *d;

    while (isspace((unsigned char)str[i]))
        i++;

    if (str[i] == '+' || str[i] == '-') {
        if (str[i] == '-') sign = -1;
        i++;
    }

    start = i;

    while (isdigit((unsigned char)str[i]))
        i++;

    len = i - start;

    if (len == 0)
        return 0;

    while (isspace((unsigned char)str[i]))
        i++;

    if (str[i] != '\0')
        return 0;

    while (len > 1 && str[start] == '0') {
        start++;
        len--;
    }

    d = malloc(len);
    if (!d) return 0;

    for (i = 0; i < len; i++)
        d[i] = (unsigned char)(str[start + len - 1 - i] - '0');

    free(num->digits);
    num->digits = d;
    num->size = len;
    num->sign = (len == 1 && d[0] == 0) ? 0 : sign;

    return 1;
}

char *bigint_to_string(const BigInt *num)
{
    char *s;
    size_t i, pos = 0;

    s = malloc(num->size + (num->sign < 0 ? 2 : 1));
    if (!s) return NULL;

    if (num->sign < 0)
        s[pos++] = '-';

    for (i = num->size; i-- > 0;)
        s[pos++] = (char)('0' + num->digits[i]);

    s[pos] = '\0';
    return s;
}

void bigint_print(const BigInt *num)
{
    char *s = bigint_to_string(num);

    if (s) {
        printf("%s", s);
        free(s);
    }
}

/* ---------- Utility ---------- */

int bigint_is_zero(const BigInt *num)
{
    return num->sign == 0;
}

int bigint_copy(BigInt *dest, const BigInt *src)
{
    unsigned char *d = malloc(src->size);

    if (!d) return 0;

    memcpy(d, src->digits, src->size);
    free(dest->digits);

    dest->digits = d;
    dest->size = src->size;
    dest->sign = src->sign;
    return 1;
}

/* ---------- Comparison ---------- */

int bigint_compare_abs(const BigInt *a, const BigInt *b)
{
    size_t i;

    if (a->size != b->size)
        return a->size > b->size ? 1 : -1;

    for (i = a->size; i-- > 0;) {
        if (a->digits[i] != b->digits[i])
            return a->digits[i] > b->digits[i] ? 1 : -1;
    }

    return 0;
}

int bigint_compare(const BigInt *a, const BigInt *b)
{
    if (a->sign != b->sign)
        return a->sign > b->sign ? 1 : -1;

    if (a->sign == 0)
        return 0;

    return a->sign > 0
        ? bigint_compare_abs(a, b)
        : -bigint_compare_abs(a, b);
}

/* ---------- Addition ---------- */

int bigint_add(BigInt *result, const BigInt *a, const BigInt *b)
{
    if (a->sign == 0)
        return bigint_copy(result, b);

    if (b->sign == 0)
        return bigint_copy(result, a);

    if (a->sign == b->sign) {
        if (!add_abs(result, a, b)) return 0;
        result->sign = a->sign;
        return 1;
    }

    {
        int cmp = bigint_compare_abs(a, b);

        if (cmp == 0)
            return set_zero(result);

        if (cmp > 0) {
            if (!sub_abs(result, a, b)) return 0;
            result->sign = a->sign;
        } else {
            if (!sub_abs(result, b, a)) return 0;
            result->sign = b->sign;
        }
    }

    return 1;
}

/* ---------- Subtraction ---------- */

int bigint_subtract(BigInt *result, const BigInt *a, const BigInt *b)
{
    BigInt temp;
    bigint_init(&temp);

    if (!bigint_copy(&temp, b)) {
        bigint_free(&temp);
        return 0;
    }

    if (temp.sign)
        temp.sign = -temp.sign;

    if (!bigint_add(result, a, &temp)) {
        bigint_free(&temp);
        return 0;
    }

    bigint_free(&temp);
    return 1;
}

/* ---------- Multiplication ---------- */

int bigint_multiply(BigInt *result, const BigInt *a, const BigInt *b)
{
    if (a->sign == 0 || b->sign == 0)
        return set_zero(result);

    if (!multiply_abs(result, a, b))
        return 0;

    result->sign = a->sign * b->sign;
    return 1;
}

/* ---------- Division ---------- */

int bigint_divide(BigInt *quotient, BigInt *remainder,
                  const BigInt *dividend, const BigInt *divisor)
{
    BigInt rem, q, product, d;
    size_t i;
    int qdigit;

    if (divisor->sign == 0)
        return 0;

    bigint_init(&rem);
    bigint_init(&q);
    bigint_init(&product);
    bigint_init(&d);

    if (!set_zero(&q) || !set_zero(&rem))
        goto fail;

    for (i = dividend->size; i-- > 0;) {

        /* rem = rem * 10 + next digit */
        if (!shift_add_digit(&rem, dividend->digits[i]))
            goto fail;

        qdigit = 0;

        /* Find quotient digit (0 to 9) */
        for (int dgt = 9; dgt >= 1; dgt--) {
            d.sign = 1;
            d.size = 1;
            d.digits[0] = (unsigned char)dgt;

            if (!bigint_multiply(&product, divisor, &d))
                goto fail;

            if (bigint_compare_abs(&product, &rem) <= 0) {
                qdigit = dgt;
                break;
            }
        }

        /* rem = rem - divisor * qdigit */
        if (qdigit > 0) {
            d.digits[0] = (unsigned char)qdigit;

            if (!bigint_multiply(&product, divisor, &d) ||
                !bigint_subtract(&rem, &rem, &product))
                goto fail;
        }

        /* q = q * 10 + qdigit */
        if (!shift_add_digit(&q, qdigit))
            goto fail;
    }

    trim(&q);
    trim(&rem);

    if (q.sign != 0)
        q.sign = dividend->sign == divisor->sign ? 1 : -1;

    if (rem.sign != 0)
        rem.sign = dividend->sign;

    if (!bigint_copy(quotient, &q) ||
        !bigint_copy(remainder, &rem))
        goto fail;

    bigint_free(&rem);
    bigint_free(&q);
    bigint_free(&product);
    bigint_free(&d);

    return 1;

fail:
    bigint_free(&rem);
    bigint_free(&q);
    bigint_free(&product);
    bigint_free(&d);
    return 0;
}

/* ---------- Modulo ---------- */

int bigint_modulo(BigInt *result, const BigInt *a, const BigInt *b)
{
    BigInt q, r;
    int ok;

    bigint_init(&q);
    bigint_init(&r);

    ok = bigint_divide(&q, &r, a, b);

    if (ok)
        ok = bigint_copy(result, &r);

    bigint_free(&q);
    bigint_free(&r);
    return ok;
}

/* ---------- Negation / Absolute value ---------- */

int bigint_negate(BigInt *result, const BigInt *a)
{
    if (!bigint_copy(result, a))
        return 0;

    if (result->sign)
        result->sign = -result->sign;

    return 1;
}

int bigint_abs(BigInt *result, const BigInt *a)
{
    if (!bigint_copy(result, a))
        return 0;

    if (result->sign < 0)
        result->sign = 1;

    return 1;
}

/* ---------- Power ---------- */

int bigint_power(BigInt *result, const BigInt *base,
                 unsigned int exponent)
{
    BigInt r, b, temp;

    bigint_init(&r);
    bigint_init(&b);
    bigint_init(&temp);

    if (!bigint_from_string(&r, "1") ||
        !bigint_copy(&b, base))
        goto fail;

    while (exponent) {
        if (exponent & 1) {
            if (!bigint_multiply(&temp, &r, &b))
                goto fail;

            if (!bigint_copy(&r, &temp))
                goto fail;
        }

        exponent >>= 1;

        if (exponent) {
            if (!bigint_multiply(&temp, &b, &b) ||
                !bigint_copy(&b, &temp))
                goto fail;
        }
    }

    if (!bigint_copy(result, &r))
        goto fail;

    bigint_free(&r);
    bigint_free(&b);
    bigint_free(&temp);
    return 1;

fail:
    bigint_free(&r);
    bigint_free(&b);
    bigint_free(&temp);
    return 0;
}

/* ---------- Factorial ---------- */

int bigint_factorial(BigInt *result, unsigned int n)
{
    BigInt r, x, temp;

    bigint_init(&r);
    bigint_init(&x);
    bigint_init(&temp);

    if (!bigint_from_string(&r, "1"))
        goto fail;

    for (unsigned int i = 2; i <= n; i++) {
        char s[20];

        snprintf(s, sizeof(s), "%u", i);

        if (!bigint_from_string(&x, s) ||
            !bigint_multiply(&temp, &r, &x) ||
            !bigint_copy(&r, &temp))
            goto fail;
    }

    if (!bigint_copy(result, &r))
        goto fail;

    bigint_free(&r);
    bigint_free(&x);
    bigint_free(&temp);
    return 1;

fail:
    bigint_free(&r);
    bigint_free(&x);
    bigint_free(&temp);
    return 0;
}