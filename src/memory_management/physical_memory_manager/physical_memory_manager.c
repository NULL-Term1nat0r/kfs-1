#include "physical_memory_manager.h"

extern uint32_t kernel_start;
extern uint32_t kernel_end;

#define size_bitmap	0x20000
#define bitmap_mask

void print_kernel_range(void){
        printk("kernel_start: %p kernel_end: %p\n", &kernel_start, &kernel_end);
}

void print_binary(uint32_t num) {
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
		start_bitmap[i]  = 0xa98ac7;
		print_binary(start_bitmap[i]);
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
