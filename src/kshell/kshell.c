#include "kshell.h"

static char buffer[2048];

#define REBOOT  "reboot"
#define HALT    "halt"   
#define CHANGE_COLOR "change_color"
#define DEFAULT_COLOR "default_color"
#define PRINT_KERNEL_STACK "print_kernel_stack"

static uint16_t current_index = 0;

void save_character(char c){
        buffer[current_index] = c;
        current_index++;
}

void reset_buffer(void){
        for(int i = 0; i < current_index; i++)
                buffer[i] = 0;
        current_index = 0;
}


void update_vga_parameter(void) {
    tty_t *ttys = get_ttys();
    uint8_t active_tty = get_active_tty();

    ttys[active_tty].cursor_x = 0;
    ttys[active_tty].cursor_y++;
    if (ttys[active_tty].cursor_y > 24)
        vga_scroll();
}

void reboot(void){
        vga_puts("rebooting eumel");
        update_vga_parameter();
        uint8_t good = 0x02;
        while (good & 0x02)
                good = inb(0x64);
        outb(0x64, 0xFE);
        halt();
}

void system_halt(void){
        vga_puts("halting eumel");
        update_vga_parameter();
        halt();
}

void new_color(void){
        vga_puts("updating color");
        change_color(0xF0);
        update_vga_parameter();
}

void default_color(void){
        vga_puts("changign back to default color");
        change_color(VGA_COLOR);
        update_vga_parameter();
}


int parse_command(){
        int start_index = skip_whitespaces(buffer);
        if(!ft_strcmp(REBOOT, buffer + start_index))
                reboot();
        else if(!ft_strcmp(HALT, buffer + start_index))
                system_halt();
        else if(!ft_strcmp(CHANGE_COLOR, buffer + start_index))
                new_color();
        else if(!ft_strcmp(DEFAULT_COLOR, buffer + start_index))
                default_color();
        else if(!ft_strcmp(PRINT_KERNEL_STACK, buffer + start_index))
                print_kernel_stack();
        return 0;
}


