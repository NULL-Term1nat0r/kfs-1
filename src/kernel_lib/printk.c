#include "kernel_lib.h"

static int		ft_flagcheck(t_format f, va_list *arguments);
static int		ft_putnbr_base(long int n, const char *base, int nbr_base);
static int		ft_putuint_base(unsigned long n, const char *base, unsigned int nbr_base);
static int		ft_put_padded_hex(t_format f, va_list *args);
static int		ft_putpointer(unsigned long n);
static size_t	ft_numlen_base(unsigned long n, size_t base);

static size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}

static size_t	ft_numlen_base(unsigned long n, size_t base)
{
	size_t	i;

	i = 1;
	while (n >= base)
	{
		n /= base;
		i++;
	}
	return (i);
}

static int	ft_putuint_base(unsigned long n, const char *base, unsigned int nbr_base)
{
	int	count;

	count = 0;
	if (n >= nbr_base)
		count += ft_putuint_base(n / nbr_base, base, nbr_base);
	vga_putc(base[n % nbr_base]);
	return (count + 1);
}

static int	ft_putnbr_base(long int n, const char *base, int nbr_base)
{
	int				count;
	unsigned long	un;

	count = 0;
	if (n < 0)
	{
		vga_putc('-');
		count++;
		un = (unsigned long)(-(n + 1)) + 1;
	}
	else
		un = (unsigned long)n;
	count += ft_putuint_base(un, base, (unsigned int)nbr_base);
	return (count);
}

static int	ft_put_padded_hex(t_format f, va_list *args)
{
	const char		*base;
	unsigned int	n;
	int				len;
	int				pad;

	base = (f.type == 'x') ? "0123456789abcdef" : "0123456789ABCDEF";
	n = va_arg(*args, unsigned int);
	len = (int)ft_numlen_base(n, 16);
	pad = 0;
	while (f.zero && (len + pad) < f.width)
	{
		vga_putc('0');
		pad++;
	}
	ft_putuint_base(n, base, 16);
	return (len + pad);
}

static int	ft_putpointer(unsigned long n)
{
	int	count;

	if (n == 0)
	{
		vga_puts("(nil)");
		return (5);
	}
	vga_puts("0x");
	count = 2 + ft_putuint_base(n, "0123456789abcdef", 16);
	return (count);
}

static int	ft_flagcheck(t_format f, va_list *args)
{
	const char	*s;

	if (f.type == 'd' || f.type == 'i')
		return (ft_putnbr_base(va_arg(*args, int), "0123456789", 10));
	if (f.type == 'c')
	{
		vga_putc((char)va_arg(*args, int));
		return (1);
	}
	if (f.type == 's')
	{
		s = va_arg(*args, const char *);
		if (s == NULL)
			s = "(null)";
		vga_puts(s);
		return ((int)ft_strlen(s));
	}
	if (f.type == 'u')
		return (ft_putuint_base(va_arg(*args, unsigned int), "0123456789", 10));
	if (f.type == 'x' || f.type == 'X')
		return (ft_put_padded_hex(f, args));
	if (f.type == 'p')
		return (ft_putpointer((unsigned long)va_arg(*args, void *)));
	if (f.type == 'z')
		return (ft_putuint_base(va_arg(*args, size_t), "0123456789", 10));
	if (f.type == '%')
	{
		vga_putc('%');
		return (1);
	}
	return (0);
}

static void	parse_format(const char *s, int *i, t_format *f)
{
	f->zero = 0;
	f->width = 0;
	(*i)++;
	if (s[*i] == '0')
	{
		f->zero = 1;
		(*i)++;
	}
	while (s[*i] >= '0' && s[*i] <= '9')
	{
		f->width = f->width * 10 + (s[*i] - '0');
		(*i)++;
	}
	f->type = s[*i];
	if (f->type == 'z' && (s[*i + 1] == 'u' || s[*i + 1] == 'd'))
		(*i)++;
}

int	printk(const char *s, ...)
{
	va_list		arguments;
	t_format	f;
	int			i;
	int			j;

	i = 0;
	j = 0;
	if (!s || s[i] == '\0')
		return (0);
	va_start(arguments, s);
	while (s[i] != '\0')
	{
		if (s[i] == '%')
		{
			parse_format(s, &i, &f);
			if (s[i] == '\0')
				break ;
			j += ft_flagcheck(f, &arguments);
		}
		else
		{
			vga_putc(s[i]);
			j++;
		}
		i++;
	}
	va_end(arguments);
	return (j);
}