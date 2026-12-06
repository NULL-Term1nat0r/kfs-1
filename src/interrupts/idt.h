#ifndef IDT_H
#define IDT_H

#include <stdint.h>

typedef struct {
        uint16_t        isr_low;        // lower 16-bits of handler function
        uint16_t        kernel_cs;      // GDT code segment selector (usually 0x80)
        uint8_t         reserved;       // always 0
        uint8_t         attributes;     // Gate type and flags (0x8E =  32 bit interrupt Gate Ring 0)
        uint16_t        isr_high;       // higher 16 bits of the handler function's address
} __attribute__((packed)) idt_entry_t;

typedef struct {
        uint16_t limit; // size of idt in bytes -1
        uint32_t base;  // memory address of the first idt_entry
} __attribute__((packed)) idtr_t;

void idt_set_descriptor(uint8_t vector, void* isr, uint8_t flags);
void idt_init(void);

// External assembly helpers (defined in idt_asm.asm)
extern void idt_load(idtr_t* idtr_ptr);
extern void enable_interrupts(void);
extern void disable_interrupts(void);

#endif