// File: 08_preprocessor_macros_and_cli_args.c
// Purpose: Demonstrate safe #define macros, #ifdef conditional compilation, and CLI args (argc/argv)
// Usage: gcc -DDEBUG_MODE 08_preprocessor_macros_and_cli_args.c -o cli_demo && ./cli_demo 10 25 40

#include <stdio.h>
#include <stdlib.h>

// Constant & safe parameterized macros (extra parentheses prevent precedence bugs)
#define PI 3.14159265
#define SQUARE(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define ARRAY_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))

int main(int argc, char *argv[]) {
    // 1. Preprocessor Macros & Predefined Compiler Macros
    printf("--- 1. Preprocessor Macros ---\n");
    printf("Compiled File : %s (Line %d)\n", __FILE__, __LINE__);
    printf("Build Stamp   : %s at %s\n", __DATE__, __TIME__);
    printf("SQUARE(3 + 2) : %d (safe parenthesized macro)\n", SQUARE(3 + 2));
    printf("MAX(42, 19)   : %d\n", MAX(42, 19));

    int nums[] = {10, 20, 30, 40, 50};
    printf("ARRAY_LEN     : %zu elements\n", ARRAY_LEN(nums));

    // 2. Conditional Compilation (compile with -DDEBUG_MODE to enable debug block)
    printf("\n--- 2. Conditional Compilation ---\n");
#ifdef DEBUG_MODE
    printf("[DEBUG BUILD] Extra diagnostics are ENABLED.\n");
#else
    printf("[RELEASE BUILD] Compile with 'gcc -DDEBUG_MODE ...' to enable debug logs.\n");
#endif

    // 3. Command-Line Arguments (argc and argv)
    printf("\n--- 3. Command-Line Arguments ---\n");
    printf("Program Name (argv[0]) : %s\n", argv[0]);
    printf("Total Arguments (argc) : %d\n", argc);

    if (argc < 2) {
        printf("Tip: Run from terminal with numbers, e.g.: %s 10 25 40\n", argv[0]);
    } else {
        long long sum = 0;
        for (int i = 1; i < argc; i++) {
            int val = atoi(argv[i]);
            printf("  argv[%d] = \"%s\" (as int: %d)\n", i, argv[i], val);
            sum += val;
        }
        printf("Sum of numeric CLI arguments = %lld\n", sum);
    }

    return 0;
}
