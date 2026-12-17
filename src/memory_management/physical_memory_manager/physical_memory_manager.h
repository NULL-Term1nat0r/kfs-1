#ifndef PHYSICAL_MEMORY_MANAGER_H
#define PHYSICAL_MEMORY_MANAGER_H

#include <stdint.h>
#include <stdbool.h>
#include "../../kernel_lib/kernel_lib.h"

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

void mark_frame_used(uint8_t *bitmap, uint32_t frame);
void mark_frame_free(uint8_t *bitmap, uint32_t frame);
bool is_frame_used(uint8_t *bitmap, uint32_t frame);

// void parse_mmap(multiboot_info_t *mboot_info);

#endif