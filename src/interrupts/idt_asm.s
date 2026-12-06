bits 32

global idt_load
global enable_interrupts
global disable_interrupts

; void idt_load(idtr_t *idtr ptr)
idt_load:
        mov eax, [esp + 4]      ; get the pointer to our idtr_t struct from the stack
        lidt [eax]              ; load the idt register in the CPU
        ret

; void enable_interrupts(void)
enable_interrupts:
        sti                     ; set interrupt flag CPU will now accept hardware IRQ's
        ret

; void disable_interrupts(void)
disable_interrupts:
        cli                     ; clear interrupt flag (CPU ignores hardware IRQ's)
        ret