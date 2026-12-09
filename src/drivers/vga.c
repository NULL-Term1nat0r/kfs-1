#include "vga.h"


static tty_t ttys[MAX_TTYS];
static uint8_t active_tty = 0;

static uint8_t vga_color = VGA_COLOR;

static volatile uint16_t* const vga_buffer = (uint16_t*)0xB8000;

void vga_enable_cursor(uint8_t cursor_start, uint8_t cursor_end) {
    outb(0x3D4, 0x0A);
    outb(0x3D5, (inb(0x3D5) & 0xC0) | cursor_start); // Clears bit 5 (enables cursor) & sets top scanline

    outb(0x3D4, 0x0B);
    outb(0x3D5, (inb(0x3D5) & 0xE0) | cursor_end);   // Sets bottom scanline
}

tty_t *get_ttys(void){
    return ttys;
}

uint8_t get_active_tty(void){
    return active_tty;
}



static inline uint16_t vga_entry(char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

void initialize_tty(void){
    for(int i = 0; i < MAX_TTYS; i++){
        ttys[i].cursor_x = 6;
        ttys[i].cursor_y = 0;
        ttys[i].color = vga_color;
        
        for(int j = 5; j < VGA_WIDTH * VGA_HEIGHT; j++){
            ttys[i].vga_buffer[j] = vga_entry(' ', ttys[i].color);

        }
        ttys[i].vga_buffer[0] = vga_entry('e', vga_color);
        ttys[i].vga_buffer[1] = vga_entry('u', vga_color);
        ttys[i].vga_buffer[2] = vga_entry('m', vga_color);
        ttys[i].vga_buffer[3] = vga_entry('e', vga_color);
        ttys[i].vga_buffer[4] = vga_entry('l', vga_color);
        ttys[i].vga_buffer[5] = vga_entry('>', vga_color);

    }
    overwrite_vga_buffer();
    vga_update_hw_cursor();
}

void overwrite_vga_buffer(void){
    for(int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++){
        vga_buffer[i] = ttys[active_tty].vga_buffer[i];
    }

}

void switch_tty(void) {
    active_tty = (active_tty + 1) % MAX_TTYS;
    overwrite_vga_buffer();
    vga_update_hw_cursor();
}

void switch_tty_to(uint8_t id){
    active_tty = id;
    overwrite_vga_buffer();
    vga_update_hw_cursor();
}

void vga_scroll(void) {

    // Move rows 1..24 up to rows 0..23
    for (int y = 1; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            vga_buffer[(y - 1) * VGA_WIDTH + x] = vga_buffer[y * VGA_WIDTH + x];
            ttys[active_tty].vga_buffer[(y - 1) * VGA_WIDTH + x] = ttys[active_tty].vga_buffer[y * VGA_WIDTH + x];
        }
    }

    // Clear the bottom row
    for (int x = 0; x < VGA_WIDTH; x++) {
        vga_buffer[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_entry(' ', ttys[active_tty].color);
        ttys[active_tty].vga_buffer[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_entry(' ', ttys[active_tty].color);
    }

    ttys[active_tty].cursor_y = VGA_HEIGHT - 1;
}

void vga_clear(void) {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i] = vga_entry(' ', vga_color);
        ttys[active_tty].vga_buffer[i] = vga_entry(' ', ttys[active_tty].color);
    }
    ttys[active_tty].cursor_x = 0;
    ttys[active_tty].cursor_y = 0;
}

void change_color(uint8_t new_color){
    uint16_t color_mask = 0xFF;
    ttys[active_tty].color = new_color; // <-- Add this!
    for(int i = 0; i < 2000; i++){
        vga_buffer[i] = vga_buffer[i] & color_mask;
        vga_buffer[i] |= new_color << 8;
        ttys[active_tty].vga_buffer[i] = ttys[active_tty].vga_buffer[i] & color_mask;
        ttys[active_tty].vga_buffer[i] |= new_color << 8;
    }
}

void vga_update_hw_cursor(void) {
    uint16_t cursor_pos = ttys[active_tty].cursor_y * VGA_WIDTH + ttys[active_tty].cursor_x;
    outb(0x3D4, 0x0F); //address index register (0x3d4)
    outb(0x3D5, (uint8_t)(cursor_pos & 0xFF)); //data register (0x3d4)
    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)((cursor_pos >> 8) & 0xFF));
}

void vga_move_cursor(int8_t cursor_x, int8_t cursor_y) {
    int new_x = (int)ttys[active_tty].cursor_x + cursor_x;
    int new_y = (int)ttys[active_tty].cursor_y + cursor_y;

    // Handle left/right edge wrapping (or clamping)
    if (new_x < 0) {
        if (new_y > 0) {
            new_x = VGA_WIDTH - 1;
            new_y--;
        } else {
            new_x = 0; // Already at top-left (0, 0)
        }
    } else if (new_x >= VGA_WIDTH) {
        new_x = 0;
        new_y++;
    }

    // Clamp top/bottom edges so cursor never leaves 0..24
    if (new_y < 0) {
        new_y = 0;
    } else if (new_y >= VGA_HEIGHT) {
        new_y = VGA_HEIGHT - 1;
    }

    ttys[active_tty].cursor_x = (uint8_t)new_x;
    ttys[active_tty].cursor_y = (uint8_t)new_y;

    vga_update_hw_cursor();
}

void vga_putc(char c) {

    
    if (c == '\n') {
        // if(parse_command()){
        //     vga_puts("eumel>\n");
        // }
            
        
        ttys[active_tty].cursor_x = 0;
        ttys[active_tty].cursor_y++;
        if (ttys[active_tty].cursor_y > 24)
            vga_scroll();
        if (!parse_command()) {
            ttys[active_tty].cursor_x = 0;
            ttys[active_tty].cursor_y++;
            if (ttys[active_tty].cursor_y > 24)
                vga_scroll();
        }
        // if (ttys[active_tty].cursor_y > 24)
        //     vga_scroll();
        vga_puts("eumel>");
        reset_buffer();

    }
    else if (c == '\b') {
        if (ttys[active_tty].cursor_x > 0) {
            ttys[active_tty].cursor_x--;
            vga_buffer[ttys[active_tty].cursor_y * VGA_WIDTH + ttys[active_tty].cursor_x] = vga_entry(' ',  ttys[active_tty].color);
            ttys[active_tty].vga_buffer[ttys[active_tty].cursor_y  * VGA_WIDTH + ttys[active_tty].cursor_x] = vga_entry(' ', vga_color);
        }
    } else {
        uint32_t index = ttys[active_tty].cursor_y * VGA_WIDTH + ttys[active_tty].cursor_x;
        vga_buffer[index] = vga_entry(c, ttys[active_tty].color);
        ttys[active_tty].vga_buffer[index] = vga_entry(c,  ttys[active_tty].color);

        ttys[active_tty].cursor_x++;
        if (ttys[active_tty].cursor_x >= VGA_WIDTH) {
            ttys[active_tty].cursor_x = 0;
            ttys[active_tty].cursor_y++;
        }
        save_character(c);
        


        //updating static shell buffer for command parsing
        

    }
    vga_update_hw_cursor();
    if (ttys[active_tty].cursor_y > 24)
        vga_scroll();
}

void vga_puts(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        vga_putc(str[i]);
    }
}