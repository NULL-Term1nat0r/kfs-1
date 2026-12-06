#include "pic.h"
#include "io.h"

#define PIC1_COMMAND    0x20    // Master PIC command port
#define PIC1_DATA       0x21    // Master PIC data port
#define PIC2_COMMAND    0xA0    // Slave PIC command port
#define PIC2_DATA       0xA1    // Slave PIC data port

#define PIC_EOI         0x20    // End-of-Interrupt command code

#define ICW1_INIT       0x10    // Start initialization sequence
#define ICW1_ICW4       0x01    // Tell PIC we will send ICW4
#define ICW4_8086       0x01    // Run in 8086/88 (x86) mode

void pic_remap(void){
        outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
        io_wait();
        outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
        io_wait();

        // ICW2: set new idt vector offsets
        outb(PIC1_DATA , 0x20);
        io_wait();
        outb(PIC2_DATA , 0x28);
        io_wait();

        // ICW3: Tell Master & Slave how they are wired together
        outb(PIC1_DATA, 0x04);      // Master: Slave PIC is connected to IRQ 2 (bit 2 = 00000100)
        io_wait();
        outb(PIC2_DATA, 0x02);      // Slave:  Cascade identity is 2
        io_wait();

        // ICW4: Set x86 mode
        outb(PIC1_DATA, ICW4_8086);
        io_wait();
        outb(PIC2_DATA, ICW4_8086);
        io_wait();

        // Mask (disable) ALL 16 IRQs for now so nothing fires until we are ready!
        outb(PIC1_DATA, 0xFF);      // 0xFF = 11111111 (all 8 lines masked)
        outb(PIC2_DATA, 0xFF);      // 0xFF = 11111111 (all 8 lines masked)
}

void pic_send_eoi(uint8_t irq){
        if (irq >= 8)
                outb(PIC2_COMMAND, PIC_EOI);
        outb(PIC1_COMMAND, PIC_EOI);
}

void irq_set_mask(uint8_t irq_line){
        uint16_t port = (irq_line < 8) ? PIC1_DATA : PIC2_DATA;
        if (irq_line >= 8)
                irq_line -= 8;
        
        uint8_t value = inb(port) | (1 << irq_line);
        outb(port, value);
}

void irq_clear_mask(uint8_t irq_line){
        uint16_t port = (irq_line < 8) ? PIC1_DATA : PIC2_DATA;
        if (irq_line >= 8)
                irq_line -=8;
        uint8_t value = inb(port) & ~(1 << irq_line);
        outb(port, value);
}