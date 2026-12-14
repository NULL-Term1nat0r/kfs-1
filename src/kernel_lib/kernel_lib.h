#ifndef KERNEL_LIBFT_H
# define KERNEL_LIBFT_H

# include <stdint.h>
# include <stdarg.h>
# include <stddef.h>

# include "../drivers/vga.h"

typedef struct s_list
{
	void		*content;
	struct s_list	*next;
}	t_list;

typedef struct s_format
{
	int		zero;
	int		width;
	char		type;
	int         	length;  // 0 = default, 1 = l, 2 = ll
}	t_format;

void sleep_busy(unsigned int count);
void draw_string(volatile unsigned short *vga, char *str, int *index);
void clear_screen(volatile unsigned short *vga);

int ft_strcmp(char *str_1, char *str_2);
int skip_whitespaces(char *str);

__attribute__((format(printf, 1, 2)))
int	printk(const char *s, ...);

void print_uint32_binary(uint32_t num);
void print_uint8_binary(uint8_t num);

#endif