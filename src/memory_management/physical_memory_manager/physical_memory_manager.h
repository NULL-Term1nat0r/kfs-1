#ifndef PHYSICAL_MEMORY_MANAGER_H
#define PHYSICAL_MEMORY_MANAGER_H

#include <stdint.h>
#include "../../kernel_lib/kernel_lib.h"

typedef struct mmap_entry {
        uint32_t size;
        uint64_t addr;
        uint64_t len;
        uint32_t type;
} __attribute__ ((packed)) mmap_entry_t;

typedef struct multiboot_info
{
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;

    uint32_t syms[4];

    uint32_t mmap_length;
    uint32_t mmap_addr;

} __attribute__((packed)) multiboot_info_t;


void print_kernel_range(void);
// void parse_mmap(multiboot_info_t *mboot_info);

#endif