// File: 04_bitfields_and_bitmasking.c
// Purpose: Pack hardware-style flags with struct bit-fields and perform practical bitmasking
// Sample Input: Number = 13, Bit Position k = 1

#include <stdio.h>

// Normal struct (4 unsigned ints = 16 bytes on typical 64-bit systems)
struct UnpackedFlags {
    unsigned int power_on;
    unsigned int mode;
    unsigned int error_code;
    unsigned int ready;
};

// Bit-field struct (packs all 4 fields into a single 4-byte unsigned int)
struct PackedDeviceRegister {
    unsigned int power_on   : 1; // 0 or 1
    unsigned int mode       : 2; // 0 to 3
    unsigned int error_code : 3; // 0 to 7
    unsigned int ready      : 1; // 0 or 1
};

void print_binary_16(unsigned int num) {
    for (int i = 15; i >= 0; i--) {
        printf("%u", (num >> i) & 1U);
        if (i % 4 == 0 && i != 0) printf(" ");
    }
}

int count_set_bits(unsigned int n) {
    int count = 0;
    // Brian Kernighan's algorithm: clears the lowest set bit each iteration
    while (n > 0) {
        n &= (n - 1);
        count++;
    }
    return count;
}

int main() {
    // Part 1: Struct Bit-Fields
    struct PackedDeviceRegister reg = { .power_on = 1, .mode = 2, .error_code = 5, .ready = 1 };

    printf("--- 1. Struct Bit-Fields (Memory Packing) ---\n");
    printf("sizeof(UnpackedFlags)        : %zu bytes\n", sizeof(struct UnpackedFlags));
    printf("sizeof(PackedDeviceRegister) : %zu bytes\n", sizeof(struct PackedDeviceRegister));
    printf("Register Values -> Power: %u | Mode: %u | Error: %u | Ready: %u\n\n",
           reg.power_on, reg.mode, reg.error_code, reg.ready);

    // Part 2: Practical Bitmasking Operations
    unsigned int num;
    int k;

    printf("--- 2. Practical Bitmasking ---\n");
    printf("Enter a non-negative integer (0 to 65535): ");
    scanf("%u", &num);
    printf("Enter bit position k (0 to 15): ");
    scanf("%d", &k);

    if (k < 0 || k > 15) {
        printf("Invalid bit position! Please use 0 to 15.\n");
        return 0;
    }

    unsigned int set_res    = num | (1U << k);
    unsigned int clear_res  = num & ~(1U << k);
    unsigned int toggle_res = num ^ (1U << k);
    int bit_is_set          = (num >> k) & 1U;
    int is_power_of_two     = (num > 0) && ((num & (num - 1)) == 0);

    printf("\nOriginal (%u)    : ", num); print_binary_16(num); printf("\n");
    printf("Bit %d Status     : %d\n", k, bit_is_set);
    printf("Set Bit %d        : ", k); print_binary_16(set_res); printf(" (%u)\n", set_res);
    printf("Clear Bit %d      : ", k); print_binary_16(clear_res); printf(" (%u)\n", clear_res);
    printf("Toggle Bit %d     : ", k); print_binary_16(toggle_res); printf(" (%u)\n", toggle_res);
    printf("Set Bits Count   : %d\n", count_set_bits(num));
    printf("Power of 2?      : %s\n", is_power_of_two ? "YES" : "NO");

    return 0;
}
