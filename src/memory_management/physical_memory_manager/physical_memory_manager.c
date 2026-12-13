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
#define BIOS_OFFSET     0x100000    //1024 * 1024
#define KERNEL_OFFSET   ((uintptr_t)&kernel_end - (uintptr_t)&kernel_start)
#define BITMAP_OFFSET   0x20000     //1024 * 128
#define PDE_START      0xff        //1024 * 4
#define PTE_START      0xff        //1024 * 4
#define PTE_END
#define VGA_ADDRESS     0xb8000     //vga starting_address
#define VGA_OFFSET      0x700       //2000

#define KERNEL_RAM_SIZE      0x40000000      
#define USER_RAM_SIZE           0xc0000000

#define PHYSICAL_MEMORY_CHUNK   0x400000 //1024 * 1024 * 4

#define PAGE_ALIGN_UP(addr) (((addr) + 0xFFF) & ~0xFFF)

void print_uint32_binary(uint32_t num);

uint32_t calculate_offset(void){
    return BIOS_OFFSET + KERNEL_OFFSET + BITMAP_OFFSET + PDE_START + PTE_START;
}

uint32_t *calculate_start_address_pde(void) {
    return (uint32_t *)PAGE_ALIGN_UP(BIOS_OFFSET + KERNEL_OFFSET + BITMAP_OFFSET);
}
uint32_t *calculate_start_address_pte(void) {
    return (uint32_t *)((uintptr_t)calculate_start_address_pde() + 0x1000);
}

void print_offset(void){
    printk("total_offset = %u\n", calculate_offset());
}


void init_page_table_directory(void){
    uint32_t *pde = calculate_start_address_pde();
    uint32_t *pte = calculate_start_address_pte();
    printk("pte_start_address: %p\n", pte);
    printk("pte_start_address: %u\n", pte);
    print_uint32_binary(pte);

    uint32_t ram_start = 0x0;

    bool user_space = false;
    
    for(int i  = 0; i < 10; i++){

        user_space = (i >= 256);

        page_table_entry_t page_directory_entry = {
            .present                     =   1,                 
            .read_write                  =   1,
            .user_supervisor             =   user_space,
            .page_level_write_through    =   0,
            .page_level_cache_disable    =   0,
            .accessed                    =   0,
            .dirty_bit                   =   0,
            .page_size                   =   0,
            .global                      =   0,
            .available                   =   0,
            .physical_base_address       =   ((uint32_t)pte + i) >> 12
        };

        pde[i] = page_directory_entry.raw;
        printk("index %i ", i);
        print_uint32_binary(pde[i]);

        for(int j = 0; j < 1024; j++){
            page_table_entry_t page_directory_entry = {
            .present                     =   1,                 
            .read_write                  =   1,
            .user_supervisor             =   user_space,
            .page_level_write_through    =   0,
            .page_level_cache_disable    =   0,
            .accessed                    =   0,
            .dirty_bit                   =   0,
            .page_size                   =   0,
            .global                      =   0,
            .available                   =   0,
            .physical_base_address       =   ((uintptr_t)pte + (i * 0x1000)) >> 12
            };
            
        }
        ram_start += PHYSICAL_MEMORY_CHUNK;
    }
}

void print_kernel_range(void){
        printk("kernel_start: %p kernel_end: %p\n", &kernel_start, &kernel_end);
}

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

void print_uint32_binary(uint32_t num) {
    for (int i = 31; i >= 0; i--) {
        // Shift bit 'i' to the rightmost position and mask it
        uint32_t bit = (num >> i) & 1;
        printk("%d", bit);

        // Optional: add a space every 8 bits for readability
        if (i % 8 == 0 && i != 0) {
            printk(" ");
        }
    }
    printk("\n");
}

void init_bitmap(void){

	uint32_t *start_bitmap = (uint32_t *)&kernel_end;

	for(int i = 0; i < size_bitmap; i++){
		start_bitmap[i]  = 0xff;
		// print_binary(start_bitmap[i]);
	}
}

// void parse_mmap(multiboot_info_t *mboot_info)
// {
//     printk("Multiboot flags:    %x\n", mboot_info->flags);
//     printk("Mmap address:       %x\n", mboot_info->mmap_addr);
//     printk("Mmap length:        %u\n", mboot_info->mmap_length);

//     if (!(mboot_info->flags & (1 << 6)))
//     {
//         printk("No memory map available!\n");
//         return;
//     }

//     if (mboot_info->mmap_addr == 0 || mboot_info->mmap_length == 0)
//     {
//         printk("Invalid memory map address or length!\n");
//         return;
//     }

//     uint32_t offset = 0;

//     while (offset < mboot_info->mmap_length)
//     {
//         mmap_entry_t *entry =
//             (mmap_entry_t *)(uintptr_t)(mboot_info->mmap_addr + offset);

//         if (entry->size < 20)
//         {
//             printk("Invalid mmap entry size: %u\n", entry->size);
//             return;
//         }

//         if (entry->size + sizeof(entry->size) >
//             mboot_info->mmap_length - offset)
//         {
//             printk("Mmap entry exceeds map length!\n");
//             return;
//         }

//         printk("Entry size: %u\n", entry->size);
//         printk("Address:    %llx\n", entry->addr);
//         printk("Length:     %llx\n", entry->len);
//         printk("Type:       %u\n", entry->type);

//         offset += entry->size + sizeof(entry->size);
//     }
// }
