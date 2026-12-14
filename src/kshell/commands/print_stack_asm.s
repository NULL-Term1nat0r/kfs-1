bits 32

section .text
extern stack_top
global get_esp_address
global get_esp_stack_top


get_esp_address:
        mov eax, esp
        ret

get_esp_stack_top:
        mov eax, stack_top
        ret
