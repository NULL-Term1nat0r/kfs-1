#ifndef PHYSICAL_MEMORY_MANAGER_H
#define PHYSICAL_MEMORY_MANAGER_H

#include <stdint.h>
#include <stdbool.h>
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

typedef union page_table_entry{
    struct {
        uint32_t    present                     :   1;
        uint32_t    read_write                  :   1;
        uint32_t    user_supervisor             :   1;
        uint32_t    page_level_write_through    :   1;
        uint32_t    page_level_cache_disable    :   1;
        uint32_t    accessed                    :   1;
        uint32_t    dirty_bit                   :   1;
        uint32_t    page_size                   :   1;
        uint32_t    global                      :   1;
        uint32_t    available                   :   3;
        uint32_t    physical_base_address       :   20;
    } __attribute__((packed));
    uint32_t    raw;
} page_table_entry_t;




void print_kernel_range(void);
void print_offset(void);
void init_page_table_directory(void);
void init_bitmap(void);
// void parse_mmap(multiboot_info_t *mboot_info);

#endif