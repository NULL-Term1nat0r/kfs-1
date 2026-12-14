bits 32

section .multiboot
    align 4
    dd 0x1BADB002
    dd 0x00
    dd -(0x1BADB002 + 0x00)

section .data
gdtr dw 0 ; For limit storage
     dd 0 ; For base storage

section .text
global _start
global set_global_descriptor_table
global reload_segments
extern kmain

; Step 3.3: Called from C as set_global_descriptor_table(limit, base)
set_global_descriptor_table:
    mov   ax, [esp + 4]
    mov   [gdtr], ax
    mov   eax, [esp + 8]       ; Fixed: EAX, not ESP!
    mov   [gdtr + 2], eax
    lgdt  [gdtr]
    ret

; Step 3.4: Called from C right after set_global_descriptor_table()
reload_segments:
    jmp   0x08:.reload_CS      ; 0x08 is Kernel Code Segment offset
.reload_CS:
    mov   ax, 0x10             ; 0x10 is Kernel Data Segment offset
    mov   ds, ax
    mov   es, ax
    mov   fs, ax
    mov   gs, ax
    mov   ss, ax
    ret

_start:
    cli                        ; Step 3.1: Disable interrupts
    mov esp, stack_top         ; Set up stack
    call kmain                 ; Jump to C kernel (which runs Steps 3.2, 3.3, 3.4)
.hang:
    hlt
    jmp .hang

section .bss
align 16
global stack_top 
stack_bottom:
    resb 16384
stack_top: