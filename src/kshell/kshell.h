#ifndef KSHELL
#define KSHELL

#include <stdint.h>

#include "../drivers/vga.h"
#include "../kernel_lib/kernel_lib.h"
#include "./commands/kshell_commands.h"

void reset_buffer(void);
void save_character(char c);
int parse_command();






#endif