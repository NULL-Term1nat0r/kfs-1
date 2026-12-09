#include "kmemory.h"

uint32_t page_table[1024];

// • A pages directory or pages table used 1024*4 = 4096 bytes = 4k
// • A pages table can address 1024 * 4k = 4 Mb
// • A pages directory can address 1024 (1024 4k) = 4 Gb

void set_page_table(void) {
        page_entry_t page_entry;
        int j = 9;
        for (int i = 0; i < 1024; i++) {
                page_entry = (page_entry_t) {        
                        .p         = 0,
                        .r_w      = 0,
                        .u_s      = 0,
                        .p_w_t    = 0,
                        .p_c_d    = 0,
                        .a        = 0,
                        .d        = 0,
                        .p_s      = 0,
                        .g        = 0,
                        .available = 0,
                        .physical_address = i * PAGE_SIZE};
                page_table[i] = page_entry.raw;
                if (i < 1024){
                        printk("%i: %u haha\n", i, page_table[i]);
                }
                        
                            // Maps physical frame i * 4096
        // Uncomment below if identity-mapping the first 4 MB for the kernel:
        // page_table[i].p = 1;
        // page_table[i].r_w = 1;
    }
}
