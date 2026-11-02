/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** affichage des E
*/

#include "display.h"
#include "libmy/pututils.h"
#include "libmy/computeutils.h"
#include <math.h>
#include <limits.h>

long double normalize_float(struct scientific *number)
{
    number->exponent = 0;
    if (number->nb == 0.0L)
        return number->nb;
    while (number->nb >= 10.0L) {
        number->nb /= 10.0L;
        (number->exponent)++;
    }
    while (number->nb < 1.0L) {
        number->nb *= 10.0L;
        (number->exponent)--;
    }
    return number->nb;
}

static int get_exponent_len(int exponent)
{
    int len = 2;

    if (exponent >= 10 || exponent <= -10)
        len = nbr_len((unsigned long long)(exponent < 0 ?
                -exponent : exponent), 10);
    return len;
}

static int get_scientific_len(struct block *curr, struct scientific *number)
{
    int len = my_strlen(number->sign) + 1;
    int exp_len = get_exponent_len(number->exponent);

    if (number->precision > 0 || curr->flags.is_diese)
        len += number->precision + 1;
    len += 2 + exp_len;
    return len;
}

static int print_exponent(int exponent, char type)
{
    unsigned int value = exponent < 0 ? -exponent : exponent;
    int count = 0;

    count += my_putchar(type);
    count += my_putchar(exponent < 0 ? '-' : '+');
    if (value < 10)
        count += my_putchar('0');
    count += my_put_float_integer(value);
    return count;
}

static int print_scientific(struct block *curr, struct scientific *number)
{
    int count = 0;

    count += my_put_float_integer((unsigned long long)number->nb);
    if (number->precision > 0 || curr->flags.is_diese)
        count += print_decimals(number->nb, number->precision);
    count += print_exponent(number->exponent, curr->type);
    return count;
}

int display_scientific(struct block *curr, va_list *list)
{
    struct scientific number;
    int negative;
    int len;
    int count = 0;

    number.nb = get_float(curr, list);
    number.precision = get_precision(curr);
    number.exponent = 0;
    negative = signbit(number.nb);
    if (isnan(number.nb) || isinf(number.nb))
        return print_special(number.nb, curr);
    number.sign = get_float_sign(curr, negative);
    if (negative)
        number.nb = - number.nb;
    normalize_float(&number);
    len = get_scientific_len(curr, &number);
    count += print_float_prefix(curr, len, number.sign);
    count += print_scientific(curr, &number);
    return count + pad_right(curr, len);
}
