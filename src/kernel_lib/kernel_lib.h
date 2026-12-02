#ifndef KERNEL_LIB_H
#define KERNEL_LIB_H

int ft_strlen(char *str);
void sleep_busy(unsigned int count);
void draw_string(volatile unsigned short *vga, char *str, int *index);
void clear_screen(volatile unsigned short *vga);

#endif