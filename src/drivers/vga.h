#ifndef VGA_H
#define VGA_H

#include <stdint.h>

#define VGA_WIDTH       80
#define VGA_HEIGHT      25
#define VGA_COLOR       0x0B // White text on black background

#define MAX_TTYS        8

typedef struct tty{
        uint16_t        vga_buffer[VGA_WIDTH * VGA_HEIGHT];
        uint32_t        cursor_x;
        uint32_t        cursor_y;
        uint8_t         color;
} tty_t;


void initialize_tty(void);
void vga_clear(void);
void vga_putc(char c);
void vga_puts(const char* str);
void change_color(uint8_t new_color);
void switch_tty(void);
void switch_tty_to(uint8_t id);
void vga_move_cursor(int8_t cursor_x, int8_t cursor_y);
void vga_enable_cursor(uint8_t cursor_start, uint8_t cursor_end);

#endif