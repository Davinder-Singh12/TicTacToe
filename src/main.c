#include "bigint.h"

#include <stdio.h>
#include <string.h>

#define INPUT_SIZE 4096

static void clear_input_buffer(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
        /* Discard remaining input. */
    }
}

static void print_result(const char *label,
                         const BigInt *result)
{
    printf("\n%s", label);
    bigint_print(result);
    printf("\n");
}

static int read_bigint(const char *prompt,
                       BigInt *num)
{
    char input[INPUT_SIZE];

    printf("%s", prompt);

    if (fgets(input,
              sizeof(input),
              stdin) == NULL) {
        return 0;
    }

    input[strcspn(input, "\n")] = '\0';

    if (!bigint_from_string(num,
                            input)) {

        printf("Invalid integer. "
               "Please enter a valid number.\n");

        return 0;
    }

    return 1;
}

/* ============================================================
 * Addition
 * ============================================================ */

static void addition_demo(void)
{
    BigInt a;
    BigInt b;
    BigInt result;

    bigint_init(&a);
    bigint_init(&b);
    bigint_init(&result);

    if (!read_bigint("Enter first integer: ",
                     &a)) {
        goto cleanup;
    }

    if (!read_bigint("Enter second integer: ",
                     &b)) {
        goto cleanup;
    }

    if (!bigint_add(&result,
                    &a,
                    &b)) {
        printf("Addition failed.\n");
        goto cleanup;
    }

    print_result("Result: ",
                 &result);

cleanup:

    bigint_free(&a);
    bigint_free(&b);
    bigint_free(&result);
}

/* ============================================================
 * Subtraction
 * ============================================================ */

static void subtraction_demo(void)
{
    BigInt a;
    BigInt b;
    BigInt result;

    bigint_init(&a);
    bigint_init(&b);
    bigint_init(&result);

    if (!read_bigint("Enter first integer: ",
                     &a)) {
        goto cleanup;
    }

    if (!read_bigint("Enter second integer: ",
                     &b)) {
        goto cleanup;
    }

    if (!bigint_subtract(&result,
                         &a,
                         &b)) {
        printf("Subtraction failed.\n");
        goto cleanup;
    }

    print_result("Result: ",
                 &result);

cleanup:

    bigint_free(&a);
    bigint_free(&b);
    bigint_free(&result);
}

/* ============================================================
 * Multiplication
 * ============================================================ */

static void multiplication_demo(void)
{
    BigInt a;
    BigInt b;
    BigInt result;

    bigint_init(&a);
    bigint_init(&b);
    bigint_init(&result);

    if (!read_bigint("Enter first integer: ",
                     &a)) {
        goto cleanup;
    }

    if (!read_bigint("Enter second integer: ",
                     &b)) {
        goto cleanup;
    }

    if (!bigint_multiply(&result,
                         &a,
                         &b)) {
        printf("Multiplication failed.\n");
        goto cleanup;
    }

    print_result("Result: ",
                 &result);

cleanup:

    bigint_free(&a);
    bigint_free(&b);
    bigint_free(&result);
}

/* ============================================================
 * Division
 * ============================================================ */

static void division_demo(void)
{
    BigInt dividend;
    BigInt divisor;
    BigInt quotient;
    BigInt remainder;

    bigint_init(&dividend);
    bigint_init(&divisor);
    bigint_init(&quotient);
    bigint_init(&remainder);

    if (!read_bigint("Enter dividend: ",
                     &dividend)) {
        goto cleanup;
    }

    if (!read_bigint("Enter divisor: ",
                     &divisor)) {
        goto cleanup;
    }

    if (bigint_is_zero(&divisor)) {
        printf("Error: Division by zero "
               "is not allowed.\n");
        goto cleanup;
    }

    if (!bigint_divide(&quotient,
                       &remainder,
                       &dividend,
                       &divisor)) {

        printf("Division failed.\n");
        goto cleanup;
    }

    print_result("Quotient: ",
                 &quotient);

    print_result("Remainder: ",
                 &remainder);

cleanup:

    bigint_free(&dividend);
    bigint_free(&divisor);
    bigint_free(&quotient);
    bigint_free(&remainder);
}

/* ============================================================
 * Modulo
 * ============================================================ */

static void modulo_demo(void)
{
    BigInt a;
    BigInt b;
    BigInt result;

    bigint_init(&a);
    bigint_init(&b);
    bigint_init(&result);

    if (!read_bigint("Enter first integer: ",
                     &a)) {
        goto cleanup;
    }

    if (!read_bigint("Enter second integer: ",
                     &b)) {
        goto cleanup;
    }

    if (bigint_is_zero(&b)) {
        printf("Error: Modulo by zero "
               "is not allowed.\n");
        goto cleanup;
    }

    if (!bigint_modulo(&result,
                       &a,
                       &b)) {

        printf("Modulo operation failed.\n");
        goto cleanup;
    }

    print_result("Remainder: ",
                 &result);

cleanup:

    bigint_free(&a);
    bigint_free(&b);
    bigint_free(&result);
}

/* ============================================================
 * Power
 * ============================================================ */

static void power_demo(void)
{
    BigInt base;
    BigInt result;
    unsigned int exponent;

    bigint_init(&base);
    bigint_init(&result);

    if (!read_bigint("Enter base: ",
                     &base)) {
        goto cleanup;
    }

    printf("Enter exponent: ");

    if (scanf("%u",
              &exponent) != 1) {

        printf("Invalid exponent.\n");
        clear_input_buffer();
        goto cleanup;
    }

    clear_input_buffer();

    if (!bigint_power(&result,
                      &base,
                      exponent)) {

        printf("Power calculation failed.\n");
        goto cleanup;
    }

    print_result("Result: ",
                 &result);

cleanup:

    bigint_free(&base);
    bigint_free(&result);
}

/* ============================================================
 * Factorial
 * ============================================================ */

static void factorial_demo(void)
{
    BigInt result;
    unsigned int n;

    bigint_init(&result);

    printf("Enter a non-negative integer: ");

    if (scanf("%u",
              &n) != 1) {

        printf("Invalid input.\n");
        clear_input_buffer();
        goto cleanup;
    }

    clear_input_buffer();

    if (!bigint_factorial(&result,
                          n)) {

        printf("Factorial calculation failed.\n");
        goto cleanup;
    }

    print_result("Result: ",
                 &result);

cleanup:

    bigint_free(&result);
}

/* ============================================================
 * Comparison
 * ============================================================ */

static void comparison_demo(void)
{
    BigInt a;
    BigInt b;
    int comparison;

    bigint_init(&a);
    bigint_init(&b);

    if (!read_bigint("Enter first integer: ",
                     &a)) {
        goto cleanup;
    }

    if (!read_bigint("Enter second integer: ",
                     &b)) {
        goto cleanup;
    }

    comparison =
        bigint_compare(&a, &b);

    printf("\n");

    if (comparison > 0) {
        printf("First number is greater "
               "than second number.\n");
    } else if (comparison < 0) {
        printf("First number is smaller "
               "than second number.\n");
    } else {
        printf("Both numbers are equal.\n");
    }

cleanup:

    bigint_free(&a);
    bigint_free(&b);
}

/* ============================================================
 * Menu
 * ============================================================ */

static void display_menu(void)
{
    printf("\n");
    printf("============================================\n");
    printf("        BIGINT ARBITRARY PRECISION C        \n");
    printf("============================================\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Modulo\n");
    printf("6. Power\n");
    printf("7. Factorial\n");
    printf("8. Compare Numbers\n");
    printf("0. Exit\n");
    printf("============================================\n");
    printf("Enter your choice: ");
}

/* ============================================================
 * Main
 * ============================================================ */

int main(void)
{
    int choice;

    printf("\n");
    printf("============================================\n");
    printf("      BIGINT ARBITRARY PRECISION ARITHMETIC \n");
    printf("============================================\n");
    printf("Perform arithmetic on integers of arbitrary size.\n");

    while (1) {

        display_menu();

        if (scanf("%d",
                  &choice) != 1) {

            printf("Invalid choice. "
                   "Please enter a number.\n");

            clear_input_buffer();
            continue;
        }

        clear_input_buffer();

        switch (choice) {

            case 1:
                addition_demo();
                break;

            case 2:
                subtraction_demo();
                break;

            case 3:
                multiplication_demo();
                break;

            case 4:
                division_demo();
                break;

            case 5:
                modulo_demo();
                break;

            case 6:
                power_demo();
                break;

            case 7:
                factorial_demo();
                break;

            case 8:
                comparison_demo();
                break;

            case 0:
                printf("\nThank you for using BigInt.\n");
                return 0;

            default:
                printf("Invalid choice. "
                       "Please select 0 to 8.\n");
        }
    }

    return 0;
}