
#include "kernel_lib.h"

static int      ft_flagcheck(t_format f, va_list *arguments);
static int      ft_putnbr_base(long long n, const char *base, int nbr_base);
static int      ft_putuint_base(unsigned long long n, const char *base, unsigned int nbr_base);
static int      ft_put_padded_hex(t_format f, va_list *args);
static int      ft_putpointer(unsigned long n);
static int 	ft_numlen_base(unsigned long long n, unsigned int base);

static int ft_putchar(char c)
{
    vga_putc(c);
    return 1;
}

static int ft_putstr(const char *s)
{
    int count = 0;

    if (!s)
        s = "(null)";

    while (*s)
        count += ft_putchar(*s++);

    return count;
}

/* ------------------------------------------------------------ */
/* 64-bit division without / or %                               */
/* ------------------------------------------------------------ */

/*
** Divides a 64-bit value by a small integer.
** Returns the quotient and stores the remainder.
**
** This avoids compiler-generated calls to:
** __udivdi3
** __umoddi3
*/

static unsigned long long ft_divmod(unsigned long long n, unsigned int base, unsigned int *remainder)
{
    unsigned long long quotient = 0;
    unsigned int rem = 0;
    int bit;

    for (bit = 63; bit >= 0; bit--)
    {
        rem = (rem << 1) | (unsigned int)((n >> bit) & 1ULL);

        if (rem >= base)
        {
            rem -= base;
            quotient |= (1ULL << bit);
        }
    }

    *remainder = rem;
    return quotient;
}

/* ------------------------------------------------------------ */
/* Number conversion                                            */
/* ------------------------------------------------------------ */

static int ft_numlen_base(
    unsigned long long n,
    unsigned int base)
{
    int len = 0;
    unsigned int remainder;

    if (n == 0)
        return 1;

    while (n > 0)
    {
        n = ft_divmod(n, base, &remainder);
        len++;
    }

    return len;
}

/*
** Prints an unsigned number in the requested base.
** Supports 32-bit and 64-bit values.
*/

static int ft_putuint_base(unsigned long long n, const char *base, unsigned int base_len)
{
    char buffer[65];
    int i = 0;
    unsigned int remainder;

    if (n == 0)
        return ft_putchar('0');

    while (n > 0)
    {
        n = ft_divmod(n, base_len, &remainder);
        buffer[i++] = base[remainder];
    }

    while (i > 0)
        ft_putchar(buffer[--i]);

    return ft_numlen_base(n, base_len);
}

/*
** Prints a signed integer without overflowing on LLONG_MIN.
*/

static int ft_putsigned(long long n, const char *base, unsigned int base_len, int width, int zero)
{
    unsigned long long magnitude;
    int negative = (n < 0);
    int digits;
    int padding = 0;
    int count = 0;

    /*
    ** Unsigned subtraction handles LLONG_MIN safely.
    */
    if (negative)
        magnitude = 0ULL - (unsigned long long)n;
    else
        magnitude = (unsigned long long)n;

    digits = ft_numlen_base(magnitude, base_len);

    if (negative)
        digits++;

    if (width > digits)
        padding = width - digits;

    if (!zero)
    {
        while (padding-- > 0)
            count += ft_putchar(' ');
    }

    if (negative)
        count += ft_putchar('-');

    if (zero)
    {
        while (padding-- > 0)
            count += ft_putchar('0');
    }

    count += ft_putuint_base(magnitude, base, base_len);

    return count;
}

/*
** Prints an unsigned integer with optional width and padding.
*/

static int ft_putunsigned(unsigned long long n, const char *base, unsigned int base_len, int width, int zero)
{
    int digits = ft_numlen_base(n, base_len);
    int padding = 0;
    int count = 0;

    if (width > digits)
        padding = width - digits;

    if (!zero)
    {
        while (padding-- > 0)
            count += ft_putchar(' ');
    }

    if (zero)
    {
        while (padding-- > 0)
            count += ft_putchar('0');
    }

    /*
    ** ft_putuint_base prints the number.
    */
    {
        char buffer[65];
        int i = 0;
        unsigned int remainder;

        if (n == 0)
            return count + ft_putchar('0');

        while (n > 0)
        {
            n = ft_divmod(n, base_len, &remainder);
            buffer[i++] = base[remainder];
        }

        while (i > 0)
            count += ft_putchar(buffer[--i]);
    }

    return count;
}

/* ------------------------------------------------------------ */
/* Format parsing                                               */
/* ------------------------------------------------------------ */

static t_format parse_format(const char **format)
{
    t_format f;

    f.type = 0;
    f.zero = 0;
    f.width = 0;
    f.length = 0;

    if (**format == '0')
    {
        f.zero = 1;
        (*format)++;
    }

    while (**format >= '0' && **format <= '9')
    {
        f.width = (f.width * 10) + (**format - '0');
        (*format)++;
    }

    if (**format == 'l')
    {
        f.length = 1;
        (*format)++;

        if (**format == 'l')
        {
            f.length = 2;
            (*format)++;
        }
    }
    else if (**format == 'z')
    {
        f.length = 3;
        (*format)++;
    }

    f.type = **format;

    if (**format)
        (*format)++;

    return f;
}

/* ------------------------------------------------------------ */
/* Argument handling                                            */
/* ------------------------------------------------------------ */

static int ft_flagcheck(t_format f, va_list *args)
{
    static const char lower_hex[] = "0123456789abcdef";
    static const char upper_hex[] = "0123456789ABCDEF";
    static const char decimal[] = "0123456789";
    unsigned long long unsigned_value;
    long long signed_value;
    void *ptr;

    switch (f.type)
    {
        case 'd':
        case 'i':
            if (f.length == 1)
                signed_value = va_arg(*args, long);
            else if (f.length == 2)
                signed_value = va_arg(*args, long long);
            else
                signed_value = va_arg(*args, int);

            return ft_putsigned(
                signed_value, decimal, 10, f.width, f.zero);

        case 'u':
            if (f.length == 1)
                unsigned_value = va_arg(*args, unsigned long);
            else if (f.length == 2)
                unsigned_value = va_arg(*args, unsigned long long);
            else if (f.length == 3)
                unsigned_value = va_arg(*args, size_t);
            else
                unsigned_value = va_arg(*args, unsigned int);

            return ft_putunsigned(
                unsigned_value, decimal, 10, f.width, f.zero);

        case 'x':
            if (f.length == 1)
                unsigned_value = va_arg(*args, unsigned long);
            else if (f.length == 2)
                unsigned_value = va_arg(*args, unsigned long long);
            else if (f.length == 3)
                unsigned_value = va_arg(*args, size_t);
            else
                unsigned_value = va_arg(*args, unsigned int);

            return ft_putunsigned(
                unsigned_value, lower_hex, 16, f.width, f.zero);

        case 'X':
            if (f.length == 1)
                unsigned_value = va_arg(*args, unsigned long);
            else if (f.length == 2)
                unsigned_value = va_arg(*args, unsigned long long);
            else if (f.length == 3)
                unsigned_value = va_arg(*args, size_t);
            else
                unsigned_value = va_arg(*args, unsigned int);

            return ft_putunsigned(
                unsigned_value, upper_hex, 16, f.width, f.zero);

        case 'p':
            ptr = va_arg(*args, void *);

            if (!ptr)
                return ft_putstr("(nil)");

            ft_putchar('0');
            ft_putchar('x');

            return 2 + ft_putunsigned(
                (uintptr_t)ptr, lower_hex, 16, 0, 0);

        case 'c':
            return ft_putchar((char)va_arg(*args, int));

        case 's':
            return ft_putstr(va_arg(*args, const char *));

        case '%':
            return ft_putchar('%');

        default:
            ft_putchar('%');
            return ft_putchar(f.type);
    }
}

/* ------------------------------------------------------------ */
/* printk                                                       */
/* ------------------------------------------------------------ */

int printk(const char *format, ...)
{
    va_list args;
    int count = 0;
    t_format f;

    if (!format)
        return 0;

    va_start(args, format);

    while (*format)
    {
        if (*format != '%')
        {
            count += ft_putchar(*format++);
            continue;
        }

        format++;

        if (*format == '\0')
        {
            count += ft_putchar('%');
            break;
        }

        f = parse_format(&format);
        count += ft_flagcheck(f, &args);
    }

    va_end(args);
    return count;
}