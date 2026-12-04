// File: 03_union_enum_and_memory_padding.c
// Purpose: Compare struct vs union memory, use enums, and inspect struct alignment with offsetof()

#include <stdio.h>
#include <stddef.h>

// 1. Struct vs Union comparison
struct DataStruct {
    int i;
    double d;
    char tag;
};

union DataUnion {
    int i;
    double d;
    char tag;
};

// 2. Enum for readable state management
typedef enum {
    TASK_PENDING = 0,
    TASK_RUNNING,
    TASK_COMPLETED,
    TASK_FAILED
} TaskStatus;

const char *status_to_string(TaskStatus status) {
    switch (status) {
        case TASK_PENDING:   return "PENDING";
        case TASK_RUNNING:   return "RUNNING";
        case TASK_COMPLETED: return "COMPLETED";
        case TASK_FAILED:    return "FAILED";
        default:             return "UNKNOWN";
    }
}

// 3. Struct memory padding demonstration (same fields, different order)
struct PoorlyOrdered {
    char a;   // 1 byte + 3 bytes padding
    int b;    // 4 bytes
    char c;   // 1 byte + 3 bytes trailing padding
};

struct WellOrdered {
    int b;    // 4 bytes
    char a;   // 1 byte
    char c;   // 1 byte + 2 bytes trailing padding
};

int main() {
    // Part 1: Union memory sharing
    union DataUnion u;
    printf("--- 1. Struct vs Union Memory ---\n");
    printf("sizeof(struct DataStruct) : %zu bytes (each field has its own space)\n", sizeof(struct DataStruct));
    printf("sizeof(union DataUnion)   : %zu bytes (all fields share the largest member's space)\n\n", sizeof(union DataUnion));

    u.i = 100;
    printf("Set u.i = 100     -> u.i = %d\n", u.i);
    u.d = 98.75;
    printf("Set u.d = 98.75   -> u.d = %.2lf (overwrites u.i in shared memory)\n", u.d);
    u.tag = 'A';
    printf("Set u.tag = 'A'   -> u.tag = '%c'\n\n", u.tag);

    // Part 2: Enum state demonstration
    printf("--- 2. Enum Status Flags ---\n");
    TaskStatus current = TASK_RUNNING;
    printf("Current Status : %s (numeric value = %d)\n", status_to_string(current), current);
    current = TASK_COMPLETED;
    printf("Updated Status : %s (numeric value = %d)\n\n", status_to_string(current), current);

    // Part 3: Memory padding & alignment
    printf("--- 3. Struct Memory Padding & Alignment ---\n");
    printf("struct PoorlyOrdered (char, int, char): %zu bytes\n", sizeof(struct PoorlyOrdered));
    printf("  Offsets -> a: %zu | b: %zu | c: %zu\n",
           offsetof(struct PoorlyOrdered, a),
           offsetof(struct PoorlyOrdered, b),
           offsetof(struct PoorlyOrdered, c));

    printf("struct WellOrdered   (int, char, char): %zu bytes\n", sizeof(struct WellOrdered));
    printf("  Offsets -> b: %zu | a: %zu | c: %zu\n",
           offsetof(struct WellOrdered, b),
           offsetof(struct WellOrdered, a),
           offsetof(struct WellOrdered, c));

    return 0;
}
