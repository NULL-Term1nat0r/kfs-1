#include "kernel_lib.h"

void print_uint8_binary(uint8_t num) {
    for (int i = 7; i >= 0; i--) {
        // Shift bit 'i' to the rightmost position and mask it
        uint8_t bit = (num >> i) & 1;
        printk("%d", bit);

        // Optional: add a space every 8 bits for readability
        if (i % 8 == 0 && i != 0) {
            printk(" ");
        }
    }
    printk("\n");
}