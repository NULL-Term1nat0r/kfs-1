#include "kshell.h"

static char buffer[2048];

#define REBOOT  "reboot"
#define HALT    "halt"   
#define CHANGE_COLOR "change_color"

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


int reboot(void){
        vga_puts("rebooting eumel");
        update_vga_parameter();
        return 0;
}

int halt(void){
        vga_puts("halting eumel");
        update_vga_parameter();
        return 0;
}

int new_color(void){
        vga_puts("updating color");
        change_color(0xF0);
        update_vga_parameter();
        return 0;
}


int parse_command(){
        int start_index = skip_whitespaces(buffer);
        if(!ft_strcmp(REBOOT, buffer + start_index))
                return reboot();
        else if(!ft_strcmp(HALT, buffer + start_index))
                return halt();
        else if(!ft_strcmp(CHANGE_COLOR, buffer + start_index))
                return new_color();
        return 1;
}


