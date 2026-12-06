bits 32

global irq1_stub
extern keyboard_handler

irq1_stub:
        pusha
        call keyboard_handler
        popa
        iret
