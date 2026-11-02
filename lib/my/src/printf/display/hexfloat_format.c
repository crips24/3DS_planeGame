/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** arrondi et longueur pour %a %A
*/

#include "display.h"
#include "libmy/pututils.h"

static void round_frac(struct block *curr, struct hexfloat *h)
{
    int shift;
    unsigned long long all;
    unsigned long long rem;
    unsigned long long half;

    if (curr->precision < 0 || curr->precision >= h->nd)
        return;
    shift = 4 * (h->nd - curr->precision);
    all = ((unsigned long long)h->lead << (4 * h->nd)) | h->frac;
    rem = all & ((1ULL << shift) - 1);
    half = 1ULL << (shift - 1);
    all >>= shift;
    if (rem > half || (rem == half && (all & 1)))
        all++;
    h->nd = curr->precision;
    h->lead = all >> (4 * h->nd);
    h->frac = all & ((1ULL << (4 * h->nd)) - 1);
}

static void trim_frac(struct block *curr, struct hexfloat *h)
{
    if (curr->precision >= 0)
        return;
    while (h->nd > 0 && (h->frac & 0xF) == 0) {
        h->frac >>= 4;
        h->nd--;
    }
}

int prepare_hexfloat(struct block *curr, struct hexfloat *h, char *sign)
{
    int len;
    int abs_exp;

    round_frac(curr, h);
    trim_frac(curr, h);
    if (h->lead == 16) {
        h->lead = 1;
        h->exp += 4;
    }
    abs_exp = h->exp;
    if (abs_exp < 0)
        abs_exp = -abs_exp;
    len = my_strlen(sign) + 5 + h->nd + nbr_len(abs_exp, 10);
    if (h->nd > 0 || curr->flags.is_diese)
        len++;
    if (curr->precision > h->nd)
        len += curr->precision - h->nd;
    return len;
}
