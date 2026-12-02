#include "kernel.h"
#include "kernel_lib/kernel_lib.h"
#include "interrupts/interrupt.h"

extern void set_global_descriptor_table(uint16_t limit, uint32_t base);
extern void reload_segments(void);

uint64_t gdt[5];


void kmain(void)
{
    volatile unsigned short *vga = (volatile unsigned short *)0xB8000;

    clear_screen(vga);
    int index = 0;
    draw_string(vga, "4242\n4242\n", &index);
    draw_string(vga, "4242\n", &index);

    init_gdt(gdt);
    set_global_descriptor_table(sizeof(gdt) - 1, (uint32_t)gdt);
    reload_segments();
    idt_init();

    while(1){
        vga[index] = 0x0F << 8 | '|';
        sleep_busy(10);
        vga[index] = 0x0F << 8 | ' ';
        sleep_busy(10);
    }
}