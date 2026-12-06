#include "vga.h"


static tty_t ttys[MAX_TTYS];
static uint8_t active_tty = 0;

static uint8_t vga_color = VGA_COLOR;

static volatile uint16_t* const vga_buffer = (uint16_t*)0xB8000;

static inline uint16_t vga_entry(char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

void initialize_tty(void){
    for(int i = 0; i < MAX_TTYS; i++){
        for(int j = 0; j < VGA_WIDTH * VGA_HEIGHT; j++){
            ttys[i].vga_buffer[j] = 0;
            ttys[i].cursor_x = 0;
            ttys[i].cursor_y = 0;
            ttys[i].color = 0x0F;
        }
    }
}

static void overwrite_vga_buffer(void){
    for(int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++){
        vga_buffer[i] = ttys[active_tty].vga_buffer[i];
    }

}

void switch_tty(void) {
    active_tty = (active_tty + 1) % MAX_TTYS;
    overwrite_vga_buffer();
}

void switch_tty_to(uint8_t id){
    active_tty = id;
    overwrite_vga_buffer();
}

static void vga_scroll(void) {
    if (ttys[active_tty].cursor_y < VGA_HEIGHT) 
        return;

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
    vga_color = new_color;
    for(int i = 0; i < 2000; i++){
        vga_buffer[i] = vga_buffer[i] & color_mask;
        vga_buffer[i] |= new_color << 8;
        ttys[active_tty].vga_buffer[i] = ttys[active_tty].vga_buffer[i] & color_mask;
        ttys[active_tty].vga_buffer[i] |= new_color << 8;
    }
}

void vga_putc(char c) {
    if (c == '\n') {
        ttys[active_tty].cursor_x = 0;
        ttys[active_tty].cursor_y++; 

    }
    else if (c == 0x1d){
        ttys[active_tty].color = 0x1B;
        vga_color = 0x1B;
        change_color(0x1B);
    } 
    // else if (c == 0x1d){
    //     ttys[active_tty].color = 0x1B;
    //     change_color();
    // }
    else if (c == '\b') {
        if (ttys[active_tty].cursor_x> 0) {
            ttys[active_tty].cursor_x--;
            vga_buffer[ttys[active_tty].cursor_y * VGA_WIDTH + ttys[active_tty].cursor_x] = vga_entry(' ', vga_color);
            ttys[active_tty].vga_buffer[ttys[active_tty].cursor_y  * VGA_WIDTH + ttys[active_tty].cursor_x] = vga_entry(' ', vga_color);
        }
    } else {
        uint32_t index = ttys[active_tty].cursor_y * VGA_WIDTH + ttys[active_tty].cursor_x;
        vga_buffer[index] = vga_entry(c, vga_color);
        ttys[active_tty].vga_buffer[index] = vga_entry(c, vga_color);

        ttys[active_tty].cursor_x++;
        if (ttys[active_tty].cursor_x >= VGA_WIDTH) {
            ttys[active_tty].cursor_x = 0;
            ttys[active_tty].cursor_y++;
        }
    }

    vga_scroll();
}

void vga_puts(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        vga_putc(str[i]);
    }
}