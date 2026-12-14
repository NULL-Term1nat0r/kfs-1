#include "keyboard.h"
#include "vga.h"
#include "../interrupts/idt.h"
#include "../interrupts/pic.h"
#include "../interrupts/io.h"
#include <stdbool.h>



extern void irq1_stub(void);

static bool e0_prefix = false;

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

    vga_enable_cursor(14, 15);
}

int check_key_combinations(uint16_t scancode) {
    if (ctrl_pressed && scancode == TILDE_MAKE) {
        switch_tty(); // Cycle to next TTY
        return 1;
    }
    if (alt_pressed && scancode >= KEY_F1 && scancode <= KEY_F8) {
        switch_tty_to(scancode - KEY_F1); // Jump directly to TTY 0..7!
        return 1;
    }
    return 0;
}


void keyboard_handler(void) {
    uint8_t raw = inb(0x60);

    // 1. If 0xE0 arrives, save state, acknowledge the PIC, and wait for the next byte
    if (raw == 0xE0) {
        e0_prefix = true;
        pic_send_eoi(1);
        return;
    }

    // 2. Combine 0xE0 prefix with raw byte into a 16-bit scancode (e.g., 0xE038)
    uint16_t scancode = e0_prefix ? (0xE000 | raw) : raw;
    e0_prefix = false;

    // 3. Track modifier keys (both Left and Right)
    if (scancode == LCTLR_MAKE || scancode == RCTLR_MAKE) {
        ctrl_pressed = true;
    } else if (scancode == LCTLR_BREAK || scancode == RCTLR_BREAK) {
        ctrl_pressed = false;
    } else if (scancode == LSHIFT_MAKE || scancode == RSHIFT_MAKE) {
        shift_pressed = true;
    } else if (scancode == LSHIFT_BREAK || scancode == RSHIFT_BREAK) {
        shift_pressed = false;
    } else if (scancode == LALT_MAKE || scancode == RALT_MAKE) {
        alt_pressed = true;
    } else if (scancode == LALT_BREAK || scancode == RALT_BREAK) {
        alt_pressed = false;

    // 4. Handle shortcuts, arrow keys, and regular printable characters
    } else if (!check_key_combinations(scancode) && !(scancode & 0x80)) {
        if (scancode == KEY_UP_MAKE) {
            vga_move_cursor(0, -1);       // Move up 1 row
        } else if (scancode == KEY_DOWN_MAKE) {
            vga_move_cursor(0, 1);        // Move down 1 row
        } else if (scancode == KEY_LEFT_MAKE) {
            vga_move_cursor(-1, 0);       // Move left 1 column
        } else if (scancode == KEY_RIGHT_MAKE) {
            vga_move_cursor(1, 0);        // Move right 1 column
        } else if (scancode < 0x80) {
            // IMPORTANT: Only index the ASCII table for 1-byte keys (< 0x80)!
            char c = shift_pressed ? scancode_to_ascii_shift[scancode]
                                   : scancode_to_ascii[scancode];
            if (c != 0) {
                shell_putc(c);
            }
        }
    }

    // ALWAYS runs at the end of the interrupt!
    pic_send_eoi(1);
}
