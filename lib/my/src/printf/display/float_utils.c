/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** helper pour les flaots
*/

#include "display.h"
#include "libmy/pututils.h"
#include "libmy/computeutils.h"
#include <math.h>
#include <limits.h>
#include <stddef.h>

static int use_float_zero(struct block *curr)
{
    return curr->flags.is_zero && !curr->flags.is_minus;
}

int get_precision(struct block *curr)
{
    if (curr->precision < 0)
        return 6;
    return curr->precision;
}

char *get_float_sign(struct block *curr, int negative)
{
    if (negative)
        return "-";
    if (curr->flags.is_plus)
        return "+";
    if (curr->flags.is_space)
        return " ";
    return "";
}

int print_decimals(long double nb, int precision)
{
    int i = 0;
    int digit;
    int count = 0;

    nb -= (unsigned long long)nb;
    count += my_putchar('.');
    while (i < precision) {
        nb *= 10;
        digit = (int)nb;
        count += my_putchar('0' + digit);
        nb -= digit;
        i++;
    }
    return count;
}

int print_float_prefix(struct block *curr, int len,
    char *sign)
{
    int count = 0;

    if (use_float_zero(curr) && curr->width > len) {
        count += my_putstr(sign);
        count += pad(curr->width - len, '0');
    } else {
        count += pad_left(curr, len);
        count += my_putstr(sign);
    }
    return count;
}

int print_special(long double nb, struct block *curr)
{
    struct block tmp = *curr;
    char *str = "nan";
    char *sign = get_float_sign(curr, signbit(nb));
    int len = 3 + my_strlen(sign);
    int count = 0;

    if (isinf(nb))
        str = "inf";
    if (curr->type == 'F' || curr->type == 'E' || curr->type == 'G')
        str = isinf(nb) ? "INF" : "NAN";
    tmp.flags.is_zero = 0;
    count += pad_left(&tmp, len);
    count += my_putstr(sign);
    count += my_putstr(str);
    return count + pad_right(&tmp, len);
}
