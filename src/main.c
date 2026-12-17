

#include "./cpu/kernel.h"
#include "kernel_lib/kernel_lib.h"
#include "./drivers/keyboard.h"
#include "./drivers/vga.h"
#include "./interrupts/idt.h"
#include "./kernel_lib/kernel_lib.h"
#include "./memory_management/kmemory/kmemory.h"
#include "./memory_management/physical_memory_manager/physical_memory_manager.h"


extern void set_global_descriptor_table(uint16_t limit, uint32_t base);
extern void reload_segments(void);

uint64_t *gdt = (uint64_t*)0x800;

extern uint32_t kernel_start;
extern uint32_t kernel_end;

void kmain(void)
{

    init_gdt(gdt);
    set_global_descriptor_table(sizeof(uint64_t) * 5 - 1, (uint32_t)gdt);
    reload_segments();
    vga_clear();
    initialize_tty();

    idt_init();
    keyboard_init();

    print_kernel_range();
    // parse_mmap(mboot_info);

    init_bitmap();
    printk("bit_test: %i\n", is_frame_used((uint8_t *)&kernel_end, 1024 * 1024 * 1024 * 3 / 4096));


    init_page_table_directory();

    printk("hallllllllllllo\n");

    while(1){
    }
}