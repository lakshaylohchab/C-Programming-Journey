// File: 09_function_pointers_and_callbacks.c
// Purpose: Use function pointers for dispatch tables, callbacks, and stdlib qsort() comparators

#include <stdio.h>
#include <stdlib.h>

// Arithmetic operations for function pointer table
double op_add(double a, double b) { return a + b; }
double op_sub(double a, double b) { return a - b; }
double op_mul(double a, double b) { return a * b; }
double op_div(double a, double b) { return (b != 0.0) ? (a / b) : 0.0; }

// Callback transformations
int double_val(int x) { return x * 2; }
int square_val(int x) { return x * x; }

// Higher-order function accepting a callback function pointer
void transform_array(int *arr, int n, int (*callback)(int)) {
    for (int i = 0; i < n; i++) {
        arr[i] = callback(arr[i]);
    }
}

// Overflow-safe qsort comparators
int compare_asc(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

int compare_desc(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (y > x) - (y < x);
}

void print_array(const int *arr, int n) {
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    // 1. Function Pointer Dispatch Table (replaces long switch-case blocks)
    double (*operations[4])(double, double) = { op_add, op_sub, op_mul, op_div };
    const char *op_names[4] = { "Add", "Subtract", "Multiply", "Divide" };

    double x = 20.0, y = 4.0;
    printf("--- 1. Function Pointer Dispatch Table (x=%.1f, y=%.1f) ---\n", x, y);
    for (int i = 0; i < 4; i++) {
        printf("%-8s -> %.2f\n", op_names[i], operations[i](x, y));
    }

    // 2. Callback Functions
    int data[] = {3, 1, 5, 2, 4};
    int n = (int)(sizeof(data) / sizeof(data[0]));

    printf("\n--- 2. Array Callbacks ---\n");
    printf("Original         : "); print_array(data, n);
    transform_array(data, n, double_val);
    printf("After double_val : "); print_array(data, n);
    transform_array(data, n, square_val);
    printf("After square_val : "); print_array(data, n);

    // 3. Standard Library qsort() with Custom Comparators
    printf("\n--- 3. qsort() with Function Pointer Comparators ---\n");
    qsort(data, n, sizeof(int), compare_asc);
    printf("Sorted Ascending : "); print_array(data, n);

    qsort(data, n, sizeof(int), compare_desc);
    printf("Sorted Descending: "); print_array(data, n);

    return 0;
}
