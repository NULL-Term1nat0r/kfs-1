#include "physical_memory_manager.h"

extern uint32_t kernel_start;
extern uint32_t kernel_end;

uint32_t pde[1024];
uint32_t pte[1024];



#define size_bitmap	0x20000
#define bitmap_mask

#define MB  0x100000 
#define GB  0x40000000
#define KB  0x400

#define PAGE_NUMBER     0x400       //1024
#define PAGE_SIZE       0x1000//4096
#define BIOS_OFFSET     0x100000    //1024 * 1024
#define KERNEL_OFFSET   ((uintptr_t)&kernel_end - (uintptr_t)&kernel_start)
#define BITMAP_OFFSET   0x20000     //1024 * 1024+ * 1024 * 4 (4GB) / 4096 * 8
#define PDE_PTE_OFFSET  0x401000   //1024 * 4 + 1024 * 1024 * 4
#define PDE_START       0xff        //1024 * 4
#define PTE_START       0xff        //1024 * 4
#define PTE_END
#define VGA_ADDRESS     0xb8000     //vga starting_address
#define VGA_OFFSET      0x700       //2000

#define KERNEL_RAM_SIZE 0x40000000      
#define USER_RAM_SIZE   0xc0000000

#define PHYSICAL_MEMORY_CHUNK_4MB   0x400000 //1024 * 1024 * 4
#define PHYSICAL_MEMORY_CHUNK_4KB   0x1000  

#define FORBIDDEN_ZONE BIOS_OFFSET + KERNEL_OFFSET + BITMAP_OFFSET + PDE_PTE_OFFSET + BIOS_OFFSET
#define FORBIDDEN_ZONE_PAGES    FORBIDDEN_ZONE / PAGE_SIZE
#define KERNEL_SPACE_RAM_START FORBIDDEN_ZONE + 1
#define KERNEL_SPACE_RAM_END    1 * GB
#define KERNEL_SPACE_PAGES      (1 * GB) - (FORBIDDEN_ZONE / PAGE_SIZE)
#define USER_SPACE_RAM_START    1 * GB + 1
#define USER_SPACE_PAGES        (3 * GB) / PAGE_SIZE
#define TOTAL_PAGES             (4 * GB) / PAGE_SIZE


#define KERNEL_ZONE_END_PAGE    (GB / PAGE_SIZE)    // Page 262.144 (1 GiB)
#define USER_ZONE_END_PAGE      TOTAL_PAGES         // Page 1.048.576 (4 GiB)



uint32_t calculate_ram_offset(void){
    return (BIOS_OFFSET + KERNEL_OFFSET + BITMAP_OFFSET + PDE_PTE_OFFSET);
}

uint32_t *calculate_start_address_pde(void) {
    return (uint32_t *)(BIOS_OFFSET + KERNEL_OFFSET + BITMAP_OFFSET);
}
uint32_t *calculate_start_address_pte(void) {
    return (uint32_t *)((uintptr_t)calculate_start_address_pde() + 0x1000);
}

void print_offset(void){
    printk("total_offset = %u\n", calculate_ram_offset());
}


void init_page_table_directory(void){
    uint32_t *pde = calculate_start_address_pde();
    uint32_t *pte = calculate_start_address_pte();

    bool user_space = false;
    
    for(int i  = 0; i < 1024; i++){

        user_space = (i >= 256);

        uint32_t *current_pt = &pte[i * 1024];

        page_table_entry_t pde_entry = {
            .present                     =   1,                 
            .read_write                  =   1,
            .user_supervisor             =   user_space,
            .physical_base_address       =   ((uint32_t)current_pt) >> 12
        };

        pde[i] = pde_entry.raw;

        for(int j = 0; j < 1024; j++){
            uint32_t phys_addr = (i * 0x400000) + (j * 0x1000);

            page_table_entry_t pte_entry = {
            .present                     =   1,                 
            .read_write                  =   1,
            .user_supervisor             =   user_space,
            .physical_base_address       =   phys_addr >> 12
            };
            current_pt[j] = pte_entry.raw;
        }
    }
}

void print_kernel_range(void){
        printk("kernel_start: %p kernel_end: %p\n", &kernel_start, &kernel_end);
}

void init_forbidden_zone(uint8_t *bitmap) {
    for (uint32_t i = 0; i < FORBIDDEN_ZONE_PAGES; i++) {
        mark_frame_used(bitmap, i);
    }
}

void init_kernel_zone(uint8_t *bitmap) {
    for (uint32_t i = FORBIDDEN_ZONE_PAGES; i < KERNEL_ZONE_END_PAGE; i++) {
        mark_frame_free(bitmap, i);
    }
}

void init_user_zone(uint8_t *bitmap) {
    for (uint32_t i = KERNEL_ZONE_END_PAGE; i < USER_ZONE_END_PAGE; i++) {
        mark_frame_free(bitmap, i);
    }
}

void init_bitmap(void){     
        uint8_t *bitmap = (uint8_t *)&kernel_end;  
        init_forbidden_zone(bitmap);
        init_kernel_zone(bitmap);
        init_user_zone(bitmap);
}

void mark_frame_used(uint8_t *bitmap, uint32_t frame) {
    bitmap[frame / 8] |= (1 << (frame % 8));
}

void mark_frame_free(uint8_t *bitmap, uint32_t frame) {
    bitmap[frame / 8] &= ~(1 << (frame % 8));
}

bool is_frame_used(uint8_t *bitmap, uint32_t frame) {
    return ((bitmap[frame / 8] >> (frame % 8)) & 1) != 0;
}




