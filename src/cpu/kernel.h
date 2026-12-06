#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>


typedef union {
    struct {
        uint8_t accessed    : 1; // Bit 0
        uint8_t rw          : 1; // Bit 1
        uint8_t dc          : 1; // Bit 2
        uint8_t executable  : 1; // Bit 3
        uint8_t descriptor  : 1; // Bit 4 (S)
        uint8_t dpl         : 2; // Bit 5-6 (nimmt direkt Werte 0..3!)
        uint8_t present     : 1; // Bit 7
    } __attribute__((packed));
    uint8_t raw;
} gdt_access_t;

typedef union {
    struct {
        uint8_t reserved    : 1; // Bit 0
        uint8_t long_mode   : 1; // Bit 2
        uint8_t size        : 1; // Bit 1
        uint8_t granularity : 1; // Bit 3
        uint8_t unused      : 4;
    } __attribute__((packed));
    uint8_t raw;
} gdt_flag_t;

typedef union {
    struct {
        uint64_t limit_low_bits         : 16; // Bit 0
        uint64_t base_low_bits          : 24; // Bit 1
        uint64_t access_bits             : 8; // Bit 2
        uint64_t limit_upper_bits       : 4; // Bit 3
        uint64_t flag_bits              : 4; // Bit 4 (S)
        uint64_t base_upper_bits        : 8; // Bit 5-6 (nimmt direkt Werte 0..3!)
    } __attribute__((packed));
    uint64_t raw;
} gdt_entry_t;

uint64_t set_gdt_entry(uint32_t base, uint32_t limit, uint8_t access_bytes, uint8_t flags);
void init_gdt(uint64_t *gdt);



#endif