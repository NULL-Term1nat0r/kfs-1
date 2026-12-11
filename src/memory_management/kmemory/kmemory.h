#ifndef KMEMORY_H
#define KMEMORY_H

#include <stdint.h>

#define PAGE_SIZE 4096


typedef union {
    struct {
        uint32_t p                : 1;  // Present
        uint32_t r_w              : 1;  // Read/Write
        uint32_t u_s              : 1;  // User/Supervisor
        uint32_t p_w_t            : 1;  // Page-Level Write-Through
        uint32_t p_c_d            : 1;  // Page-Level Cache Disable
        uint32_t a                : 1;  // Accessed
        uint32_t d                : 1;  // Dirty (0 in Page Directory)
        uint32_t p_s              : 1;  // Page Size (0 = 4KB)
        uint32_t g                : 1;  // Global
        uint32_t available        : 3;  // Free for OS use
        uint32_t physical_address : 20; // Bits 12–31 of physical address
    } __attribute__((packed));
    uint32_t raw;
} page_entry_t;



void set_page_table(void);

#endif