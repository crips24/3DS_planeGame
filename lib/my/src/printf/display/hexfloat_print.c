/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** ecriture de %a %A : 0x, chiffres, exposant
*/

#include "display.h"
#include "libmy/pututils.h"

static int put_hex(struct block *curr, struct hexfloat *h, char *digits)
{
    int count = 0;

    if (h->nd > 0 || curr->flags.is_diese)
        count += my_putchar('.');
    for (int i = h->nd - 1; i >= 0; i--)
        count += my_putchar(digits[(h->frac >> (4 * i)) & 0xF]);
    return count + pad(curr->precision - h->nd, '0');
}

static int put_exponent(struct hexfloat *h)
{
    int abs_exp = h->exp;
    int count;

    if (h->upper)
        count = my_putchar('P');
    else
        count = my_putchar('p');
    if (h->exp < 0) {
        count += my_putchar('-');
        abs_exp = -abs_exp;
    } else {
        count += my_putchar('+');
    }
    return count + my_put_unsigned_base(abs_exp, "0123456789");
}

int print_hexfloat(struct block *curr, struct hexfloat *h)
{
    char *digits = "0123456789abcdef";
    char *prefix = "0x";
    char *sign = get_float_sign(curr, h->sign);
    int len = prepare_hexfloat(curr, h, sign);
    int zeros = 0;
    int count;

    if (curr->flags.is_zero && !curr->flags.is_minus && curr->width > len)
        zeros = curr->width - len;
    if (h->upper) {
        digits = "0123456789ABCDEF";
        prefix = "0X";
    }
    count = pad_left(curr, len + zeros) + my_putstr(sign);
    count += my_putstr(prefix) + pad(zeros, '0');
    count += my_putchar(digits[h->lead]);
    count += put_hex(curr, h, digits);
    count += put_exponent(h);
    return count + pad_right(curr, len + zeros);
}
