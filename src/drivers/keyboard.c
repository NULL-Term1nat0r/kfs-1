#include "keyboard.h"
#include "vga.h"
#include "../interrupts/idt.h"
#include "../interrupts/pic.h"
#include "../interrupts/io.h"
#include <stdbool.h>



extern void irq1_stub(void);

static bool shift_pressed = false;
static bool ctrl_pressed = false;
static bool alt_pressed = false;


// US QWERTY Scan Code Set 1 (Unshifted)
static const char scancode_to_ascii[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,  '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' '
};

// US QWERTY Scan Code Set 1 (Shifted)
static const char scancode_to_ascii_shift[128] = {
    0,  27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0,   'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0,   '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*', 0, ' '
};


void keyboard_init(void) {
    // 1. Remap Master PIC to 0x20 (32) and Slave PIC to 0x28 (40)
    pic_remap();

    // 2. Register our assembly stub at IDT vector 33 (0x20 + 1)
    //    0x8E = Present, Ring 0, 32-bit Interrupt Gate
    idt_set_descriptor(33, irq1_stub, 0x8E);

    // 3. Unmask (unmute) IRQ 1 on the Master PIC so keyboard signals get through
    irq_clear_mask(1);

    // 4. Execute 'sti' so the CPU accepts hardware interrupts
    enable_interrupts();
}

int check_key_combinations(uint8_t scancode) {
    if (ctrl_pressed && scancode == TILDE_MAKE) {
        switch_tty(); // Cycle to next TTY
        return 1;
    }
    if (ctrl_pressed && scancode >= KEY_F1 && scancode <= KEY_F8) {
        switch_tty_to(scancode - KEY_F1); // Jump directly to TTY 0..7!
        return 1;
    }
    return 0;
}

void keyboard_handler(void) {
    uint8_t scancode = inb(0x60);

    if (scancode == LCTLR_MAKE) {
        ctrl_pressed = true;
    } else if (scancode == LCTLR_BREAK) {
        ctrl_pressed = false;
    } else if (scancode == LSHIFT_MAKE || scancode == RSHIFT_MAKE) {
        shift_pressed = true;
    } else if (scancode == LSHIFT_BREAK || scancode == RSHIFT_BREAK) {
        shift_pressed = false;
    } else if (!check_key_combinations(scancode) && !(scancode & 0x80)) {
        char c = shift_pressed ? scancode_to_ascii_shift[scancode]
                               : scancode_to_ascii[scancode];
        if (c != 0) {
            vga_putc(c);
        }
    }

    // ALWAYS runs, even after Ctrl + ~!
    pic_send_eoi(1);
}