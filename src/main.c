#include "./cpu/kernel.h"
#include "kernel_lib/kernel_lib.h"
#include "./drivers/keyboard.h"
#include "./drivers/vga.h"
#include "./interrupts/idt.h"

extern void set_global_descriptor_table(uint16_t limit, uint32_t base);
extern void reload_segments(void);

uint64_t gdt[5];


void kmain(void)
{
    volatile unsigned short *vga = (volatile unsigned short *)0xB8000;

    init_gdt(gdt);
    set_global_descriptor_table(sizeof(gdt) - 1, (uint32_t)gdt);
    reload_segments();
    initialize_tty();
    vga_clear();
    vga_puts("Kernel initialized. Type something:\n> ");

    idt_init();
    keyboard_init();

    while(1){

    }
}