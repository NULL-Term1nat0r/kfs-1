#include "idt.h"

__attribute__((aligned(0x10))) static idt_entry_t idt[256];
static idtr_t idtr;

void idt_set_descriptor(uint8_t vector, void *isr, uint8_t flags){
        idt_entry_t *descriptor = &idt[vector];

        descriptor->isr_low    = (uint32_t)isr & 0xFFFF;
        descriptor->kernel_cs  = 0x08;
        descriptor->reserved   = 0;
        descriptor->attributes = flags;
        descriptor->isr_high   = ((uint32_t)isr >> 16) & 0xFFFF;

}

void idt_init(void){
        idtr.base = (uint32_t)&idt[0];
        idtr.limit = ((uint16_t)sizeof(idt_entry_t) * 256) - 1;

        // load the empty idt into the CPU
        // we do not anable interrupts yet until the PIC is remapped

        idt_load(&idtr);
}