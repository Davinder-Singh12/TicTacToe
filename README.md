# BigInt in C — Arbitrary Precision Arithmetic

A C implementation of arbitrary-precision integers that supports calculations beyond the limits of standard C integer types.

## Features

- Arbitrary-precision integer representation
- Positive and negative integers
- Addition
- Subtraction
- Multiplication
- Division with quotient and remainder
- Modulo
- Power
- Factorial
- Integer comparison
- Dynamic memory allocation
- Interactive command-line calculator
- Automated test cases
- Input validation
- Division-by-zero handling

## Project Structure

```text
BigInt-C-Arbitrary-Precision-Arithmetic/
│
├── include/
│   └── bigint.h
│
├── src/
│   ├── bigint.c
│   └── main.c
│
├── tests/
│   └── test_bigint.c
│
├── .vscode/
│   └── c_cpp_properties.json
│
├── .gitignore
├── Makefile
└── README.md
```

## How It Works

BigInt stores decimal digits in dynamically allocated memory instead of using fixed-size C integer types.

For example:

```text
123456 → {6, 5, 4, 3, 2, 1}
```

The digits are stored in reverse order so that carry and borrow operations can be handled easily.

Arithmetic operations are performed using digit-by-digit algorithms.

## Build and Run

### Compile

```powershell
gcc -Wall -Wextra -Wpedantic -std=c11 -Iinclude src/bigint.c src/main.c -o bigint.exe
```

### Run

```powershell
.\bigint.exe
```

## Run Tests

Compile the test program:

```powershell
gcc -Wall -Wextra -Wpedantic -std=c11 -Iinclude src/bigint.c tests/test_bigint.c -o test_bigint.exe
```

Run the tests:

```powershell
.\test_bigint.exe
```

The test suite checks:

- Addition
- Subtraction
- Multiplication
- Division
- Modulo
- Power
- Factorial
- Comparison
- Negative numbers
- Large integers

## Technologies

- C
- Data Structures
- Algorithms
- Dynamic Memory Allocation
- GCC
- Git/GitHub

## Future Improvements

- Implement faster multiplication algorithms
- Optimize division for very large numbers
- Add GCD and LCM operations
- Add square root and other mathematical functions
- Support binary and hexadecimal representations
- Expand the automated test suite

## Author

**Davinder Singh**