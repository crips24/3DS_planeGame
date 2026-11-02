/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** affichage des floats
*/

#include "display.h"
#include "libmy/pututils.h"
#include "libmy/computeutils.h"
#include <math.h>
#include <limits.h>

static int get_float_len(struct block *curr, long double nb,
    int precision, char *sign)
{
    int integer_len = 1;
    int len;

    if (nb >= 1.0L)
        integer_len = nbr_len((unsigned long long)nb, 10);
    len = my_strlen(sign) + integer_len;
    if (precision > 0 || curr->flags.is_diese)
        len += precision + 1;
    return len;
}

static int print_float(long double nb, struct block *curr,
    int precision)
{
    int count;

    count = my_put_float_integer((unsigned long long)nb);
    if (precision > 0 || curr->flags.is_diese)
        count += print_decimals(nb, precision);
    return count;
}

int display_float(struct block *curr, va_list *list)
{
    double nb = get_float(curr, list);
    int precision = get_precision(curr);
    int negative = signbit(nb);
    char *sign;
    int len;
    int count = 0;

    if (isnan(nb) || isinf(nb))
        return print_special(nb, curr);
    sign = get_float_sign(curr, negative);
    if (negative)
        nb = -nb;
    len = get_float_len(curr, nb, precision, sign);
    count += print_float_prefix(curr, len, sign);
    count += print_float(nb, curr, precision);
    return count + pad_right(curr, len);
}
