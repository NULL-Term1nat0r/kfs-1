bits 32

global outb
global inb
global io_wait


; void outb(uint16_t port, uint8_t val)
; stakc layout when entering:
; [esp + 8] = val (2nd argument)
; [esp + 4] = port (1st argument)
; [esp] = return address

outb:
        mov dx, [esp + 4]       ;Loaf 16-bit port address into DX
        mov al, [esp + 8]       ;load 8 bit value into AL
        out dx, al              ;send byte in AL to I/O port in DX
        ret

; unint8_t inb(uint16_t port)
; stack layout when entering:
; [esp + 4] = port (1st argument)

inb:
        mov dx, [esp + 4]       ; Load 16-bit port address into DX
        xor eax, eax            ; Clear EAX so upper 24 bits are 0
        in al, dx               ; Read byte from I/O port in DX into AL
        ret                     ; C reads the 8-bit return value from AL/EAX

; void io_wait(void)
io_wait:
        xor al, al              ; AL = 0
        out 0x80, al            ; rite 0 to unused diagnostic port 0x80 (causes ~1-4us delay)
        ret