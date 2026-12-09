#include "./cpu/kernel.h"
#include "kernel_lib/kernel_lib.h"
#include "./drivers/keyboard.h"
#include "./drivers/vga.h"
#include "./interrupts/idt.h"
#include "./kernel_lib/kernel_lib.h"
#include "./kmemory/kmemory.h"


extern void set_global_descriptor_table(uint16_t limit, uint32_t base);
extern void reload_segments(void);

uint64_t gdt[5];


void kmain(void)
{

    init_gdt(gdt);
    set_global_descriptor_table(sizeof(gdt) - 1, (uint32_t)gdt);
    reload_segments();
    vga_clear();
    initialize_tty();

    idt_init();
    keyboard_init();

    set_page_table();

    printk("42\n");

    while(1){
    }
}