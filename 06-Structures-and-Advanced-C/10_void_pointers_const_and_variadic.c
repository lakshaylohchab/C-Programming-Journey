// File: 10_void_pointers_const_and_variadic.c
// Purpose: Implement type-agnostic void* swap, demonstrate const pointer rules, and write variadic functions

#include <stdio.h>
#include <stdarg.h>
#include <stddef.h>

// 1. Type-agnostic swap using void * (works for int, double, structs, etc. without malloc)
void generic_swap(void *a, void *b, size_t size_in_bytes) {
    unsigned char *p1 = (unsigned char *)a;
    unsigned char *p2 = (unsigned char *)b;

    for (size_t i = 0; i < size_in_bytes; i++) {
        unsigned char temp = p1[i];
        p1[i] = p2[i];
        p2[i] = temp;
    }
}

// 2. Variadic function: accepts a variable number of double arguments
double variadic_average(int count, ...) {
    if (count <= 0) return 0.0;

    va_list args;
    va_start(args, count);

    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += va_arg(args, double);
    }

    va_end(args);
    return sum / count;
}

// Variadic function: finds maximum among N integers
int variadic_max(int count, ...) {
    va_list args;
    va_start(args, count);

    int max_val = va_arg(args, int);
    for (int i = 1; i < count; i++) {
        int val = va_arg(args, int);
        if (val > max_val) max_val = val;
    }

    va_end(args);
    return max_val;
}

typedef struct {
    int x;
    int y;
} Point;

int main() {
    // Part 1: Generic void * Swap across 3 different types
    printf("--- 1. Generic void * Swap ---\n");
    int a = 10, b = 25;
    generic_swap(&a, &b, sizeof(int));
    printf("Swapped ints    : a = %d, b = %d\n", a, b);

    double d1 = 3.14, d2 = 9.81;
    generic_swap(&d1, &d2, sizeof(double));
    printf("Swapped doubles : d1 = %.2f, d2 = %.2f\n", d1, d2);

    Point p1 = {1, 2}, p2 = {8, 9};
    generic_swap(&p1, &p2, sizeof(Point));
    printf("Swapped structs : p1 = (%d, %d), p2 = (%d, %d)\n\n", p1.x, p1.y, p2.x, p2.y);

    // Part 2: const Pointer Rules
    printf("--- 2. const Pointer Rules ---\n");
    int val1 = 100, val2 = 200;

    // A) Pointer to const int: can point elsewhere, CANNOT modify *ptr_to_const
    const int *ptr_to_const = &val1;
    ptr_to_const = &val2; // Allowed
    // *ptr_to_const = 300; // Compile Error!

    // B) Const pointer to int: CANNOT point elsewhere, CAN modify *const_ptr
    int * const const_ptr = &val1;
    *const_ptr = 150;     // Allowed
    // const_ptr = &val2; // Compile Error!

    // C) Const pointer to const int: neither address nor value can change
    const int * const locked_ptr = &val2;

    printf("ptr_to_const -> %d (address changed safely)\n", *ptr_to_const);
    printf("const_ptr    -> %d (value modified via pointer)\n", *const_ptr);
    printf("locked_ptr   -> %d (both pointer and target are read-only)\n\n", *locked_ptr);

    // Part 3: Variadic Functions (<stdarg.h>)
    printf("--- 3. Variadic Functions (<stdarg.h>) ---\n");
    printf("Average of 3 numbers (10.5, 20.0, 30.5)     : %.2f\n",
           variadic_average(3, 10.5, 20.0, 30.5));
    printf("Average of 5 numbers (2, 4, 6, 8, 10)       : %.2f\n",
           variadic_average(5, 2.0, 4.0, 6.0, 8.0, 10.0));
    printf("Maximum of 4 integers (14, 89, -5, 62)      : %d\n",
           variadic_max(4, 14, 89, -5, 62));

    return 0;
}
