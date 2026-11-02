/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** affichage des flottants en hexadecimal : %a %A
*/

#include "display.h"
#include "libmy/pututils.h"

static void split_double(double nb, struct hexfloat *h)
{
    union {
        double d;
        unsigned long long bits;
    } u;
    int exp;

    u.d = nb;
    exp = (u.bits >> 52) & 0x7FF;
    h->sign = u.bits >> 63;
    h->frac = u.bits & 0xFFFFFFFFFFFFFULL;
    h->nd = 13;
    h->lead = (exp != 0);
    h->exp = exp - 1023;
    if (exp == 0)
        h->exp = -1022;
    if (exp == 0 && h->frac == 0)
        h->exp = 0;
    h->special = (exp == 0x7FF) + (exp == 0x7FF && h->frac != 0);
}

static void split_ldouble(long double nb, struct hexfloat *h)
{
    union {
        long double ld;
        struct {
            unsigned long long mant;
            unsigned short se;
        } p;
    } u;
    int exp;

    u.ld = nb;
    exp = u.p.se & 0x7FFF;
    h->sign = (u.p.se >> 15) & 1;
    h->lead = u.p.mant >> 60;
    h->frac = u.p.mant & 0xFFFFFFFFFFFFFFFULL;
    h->nd = 15;
    h->exp = exp - 16383 - 3;
    if (u.p.mant == 0)
        h->exp = 0;
    h->special = (exp == 0x7FFF) + (exp == 0x7FFF && (u.p.mant << 1) != 0);
}

static int display_special(struct block *curr, struct hexfloat *h)
{
    char *sign = get_float_sign(curr, h->sign);
    char *word = "inf";
    int len = my_strlen(sign) + 3;
    int count = pad_left(curr, len);

    if (h->special == 2)
        word = "nan";
    if (h->upper && h->special == 2)
        word = "NAN";
    if (h->upper && h->special == 1)
        word = "INF";
    count += my_putstr(sign);
    count += my_putstr(word);
    return count + pad_right(curr, len);
}

int display_hexfloat(struct block *curr, va_list *list)
{
    struct hexfloat h;

    if (curr->len_mod == 4)
        split_ldouble(va_arg(*list, long double), &h);
    else
        split_double(va_arg(*list, double), &h);
    h.upper = (curr->type == 'A');
    if (h.special)
        return display_special(curr, &h);
    return print_hexfloat(curr, &h);
}
