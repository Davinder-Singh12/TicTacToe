#include "bigint.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int tests_passed = 0;
static int tests_failed = 0;

static void check_result(const char *test_name,
                         const BigInt *actual,
                         const char *expected)
{
    char *actual_string =
        bigint_to_string(actual);

    if (actual_string != NULL &&
        strcmp(actual_string,
               expected) == 0) {

        printf("[PASS] %s\n",
               test_name);

        tests_passed++;

    } else {

        printf("[FAIL] %s\n",
               test_name);

        printf("       Expected: %s\n",
               expected);

        printf("       Actual:   %s\n",
               actual_string != NULL
                   ? actual_string
                   : "NULL");

        tests_failed++;
    }

    free(actual_string);
}

/* ============================================================
 * Addition Test
 * ============================================================ */

static void test_addition(void)
{
    BigInt a;
    BigInt b;
    BigInt result;

    bigint_init(&a);
    bigint_init(&b);
    bigint_init(&result);

    bigint_from_string(
        &a,
        "999999999999999999999999999999");

    bigint_from_string(
        &b,
        "1");

    bigint_add(&result,
               &a,
               &b);

    check_result(
        "Large integer addition",
        &result,
        "1000000000000000000000000000000");

    bigint_free(&a);
    bigint_free(&b);
    bigint_free(&result);
}

/* ============================================================
 * Subtraction Test
 * ============================================================ */

static void test_subtraction(void)
{
    BigInt a;
    BigInt b;
    BigInt result;

    bigint_init(&a);
    bigint_init(&b);
    bigint_init(&result);

    bigint_from_string(
        &a,
        "1000000000000000000000000000000");

    bigint_from_string(
        &b,
        "1");

    bigint_subtract(&result,
                    &a,
                    &b);

    check_result(
        "Large integer subtraction",
        &result,
        "999999999999999999999999999999");

    bigint_free(&a);
    bigint_free(&b);
    bigint_free(&result);
}

/* ============================================================
 * Negative Number Test
 * ============================================================ */

static void test_negative_numbers(void)
{
    BigInt a;
    BigInt b;
    BigInt result;

    bigint_init(&a);
    bigint_init(&b);
    bigint_init(&result);

    bigint_from_string(
        &a,
        "-500000000000000000000");

    bigint_from_string(
        &b,
        "200000000000000000000");

    bigint_add(&result,
               &a,
               &b);

    check_result(
        "Negative number addition",
        &result,
        "-300000000000000000000");

    bigint_free(&a);
    bigint_free(&b);
    bigint_free(&result);
}

/* ============================================================
 * Multiplication Test
 * ============================================================ */

static void test_multiplication(void)
{
    BigInt a;
    BigInt b;
    BigInt result;

    bigint_init(&a);
    bigint_init(&b);
    bigint_init(&result);

    bigint_from_string(
        &a,
        "123456789");

    bigint_from_string(
        &b,
        "987654321");

    bigint_multiply(&result,
                    &a,
                    &b);

    check_result(
        "Large integer multiplication",
        &result,
        "121932631112635269");

    bigint_free(&a);
    bigint_free(&b);
    bigint_free(&result);
}

/* ============================================================
 * Division Test
 * ============================================================ */

static void test_division(void)
{
    BigInt a;
    BigInt b;
    BigInt quotient;
    BigInt remainder;

    bigint_init(&a);
    bigint_init(&b);
    bigint_init(&quotient);
    bigint_init(&remainder);

    bigint_from_string(
        &a,
        "12345678901234567890");

    bigint_from_string(
        &b,
        "12345");

    bigint_divide(
        &quotient,
        &remainder,
        &a,
        &b);

    check_result(
        "Large integer division quotient",
        &quotient,
        "1000054994024671");

    check_result(
        "Large integer division remainder",
        &remainder,
        "4395");

    bigint_free(&a);
    bigint_free(&b);
    bigint_free(&quotient);
    bigint_free(&remainder);
}

/* ============================================================
 * Modulo Test
 * ============================================================ */

static void test_modulo(void)
{
    BigInt a;
    BigInt b;
    BigInt result;

    bigint_init(&a);
    bigint_init(&b);
    bigint_init(&result);

    bigint_from_string(
        &a,
        "100000000000000000000");

    bigint_from_string(
        &b,
        "97");

    bigint_modulo(&result,
                  &a,
                  &b);

    check_result(
        "Modulo operation",
        &result,
        "73");

    bigint_free(&a);
    bigint_free(&b);
    bigint_free(&result);
}

/* ============================================================
 * Power Test
 * ============================================================ */

static void test_power(void)
{
    BigInt base;
    BigInt result;

    bigint_init(&base);
    bigint_init(&result);

    bigint_from_string(
        &base,
        "2");

    bigint_power(
        &result,
        &base,
        100);

    check_result(
        "Power operation",
        &result,
        "1267650600228229401496703205376");

    bigint_free(&base);
    bigint_free(&result);
}

/* ============================================================
 * Factorial Test
 * ============================================================ */

static void test_factorial(void)
{
    BigInt result;

    bigint_init(&result);

    bigint_factorial(
        &result,
        50);

    check_result(
        "Factorial operation",
        &result,
        "30414093201713378043612608166064768844377641568960512000000000000");

    bigint_free(&result);
}

/* ============================================================
 * Comparison Test
 * ============================================================ */

static void test_comparison(void)
{
    BigInt a;
    BigInt b;

    bigint_init(&a);
    bigint_init(&b);

    bigint_from_string(
        &a,
        "999999999999999999999");

    bigint_from_string(
        &b,
        "1000000000000000000000");

    if (bigint_compare(&a, &b) < 0) {

        printf("[PASS] Integer comparison\n");
        tests_passed++;

    } else {

        printf("[FAIL] Integer comparison\n");
        tests_failed++;
    }

    bigint_free(&a);
    bigint_free(&b);
}

/* ============================================================
 * Main Test Runner
 * ============================================================ */

int main(void)
{
    printf("\n");
    printf("============================================\n");
    printf("             BIGINT TEST SUITE              \n");
    printf("============================================\n\n");

    test_addition();
    test_subtraction();
    test_negative_numbers();
    test_multiplication();
    test_division();
    test_modulo();
    test_power();
    test_factorial();
    test_comparison();

    printf("\n");
    printf("============================================\n");
    printf("Tests Passed: %d\n",
           tests_passed);

    printf("Tests Failed: %d\n",
           tests_failed);

    printf("============================================\n");

    if (tests_failed == 0) {

        printf("\nAll tests passed successfully.\n");
        return 0;

    }

    printf("\nSome tests failed.\n");
    return 1;
}