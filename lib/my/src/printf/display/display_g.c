/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** affichage des g
*/

#include "display.h"
#include "libmy/pututils.h"
#include "libmy/computeutils.h"
#include <math.h>
#include <limits.h>


static int get_trimmed_precision(long double nb, int precision)
{
    long double fraction = nb - (unsigned long long)nb;
    int last_nonzero = 0;
    int i = 0;
    int digit;

    while (i < precision) {
        fraction *= 10;
        digit = (int)fraction;
        fraction -= digit;
        if (digit != 0)
            last_nonzero = i + 1;
        i++;
    }
    return last_nonzero;
}

static int get_exponent_len(int exponent)
{
    int len = 2;

    if (exponent >= 10 || exponent <= -10)
        len = nbr_len((unsigned long long)(exponent < 0 ?
                -exponent : exponent), 10);
    return len;
}

static int get_general_len(struct block *curr, struct scientific *number,
    int scientific)
{
    int integer_len = 1;
    int len = my_strlen(number->sign);

    if (scientific) {
        len += 1 + 2 + get_exponent_len(number->exponent);
    } else {
        if (number->nb >= 1.0L)
            integer_len = nbr_len((unsigned long long)number->nb, 10);
        len += integer_len;
    }
    if (number->precision > 0 || curr->flags.is_diese)
        len += number->precision + 1;
    return len;
}

static int print_general_fixed(struct block *curr, struct scientific *number)
{
    int count = 0;

    count += my_put_float_integer((unsigned long long)number->nb);
    if (number->precision > 0 || curr->flags.is_diese)
        count += print_decimals(number->nb, number->precision);
    return count;
}

static int print_general_scientific(struct block *curr,
    struct scientific *number)
{
    int count = 0;
    char type = curr->type == 'G' ? 'E' : 'e';

    count += my_put_float_integer((unsigned long long)number->nb);
    if (number->precision > 0 || curr->flags.is_diese)
        count += print_decimals(number->nb, number->precision);
    count += my_putchar(type);
    count += my_putchar(number->exponent < 0 ? '-' : '+');
    if (number->exponent < 10 && number->exponent > -10)
        count += my_putchar('0');
    count += my_put_float_integer((unsigned int)(number->exponent < 0 ?
            -number->exponent : number->exponent));
    return count;
}

static void init_general(struct block *curr, struct scientific *number,
    va_list *list)
{
    int negative;

    number->nb = get_float(curr, list);
    number->precision = get_precision(curr);
    number->exponent = 0;
    negative = signbit(number->nb);
    number->sign = get_float_sign(curr, negative);
    if (negative)
        number->nb = -number->nb;
    if (number->precision == 0)
        number->precision = 1;
}

static int get_general_decimals(struct scientific *number, long double original,
    int scientific, int alternate)
{
    int decimals = scientific ? number->precision - 1 :
        number->precision - number->exponent - 1;

    if (decimals < 0)
        decimals = 0;
    if (!alternate)
        decimals = get_trimmed_precision(
            scientific ? number->nb : original, decimals);
    return decimals;
}

static int print_general(struct block *curr,
    struct scientific *number, int scientific)
{
    int len = get_general_len(curr, number, scientific);
    int count = print_float_prefix(curr, len, number->sign);

    if (scientific)
        count += print_general_scientific(curr, number);
    else
        count += print_general_fixed(curr, number);
    return count + pad_right(curr, len);
}

int display_general(struct block *curr, va_list *list)
{
    struct scientific number;
    long double original;
    int scientific;
    int decimals;

    init_general(curr, &number, list);
    if (isnan(number.nb) || isinf(number.nb))
        return print_special(number.nb, curr);
    original = number.nb;
    normalize_float(&number);
    scientific = number.exponent < -4 || number.exponent >= number.precision;
    decimals = get_general_decimals(&number, original,
        scientific, curr->flags.is_diese);
    if (!scientific)
        number.nb = original;
    number.precision = decimals;
    return print_general(curr, &number, scientific);
}
