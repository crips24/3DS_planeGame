/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** lit l'argument suivant avec le bon type selon le length modifier
*/

#include "display.h"

/*
** len_mod (voir printf_utils.h) :
** 0 rien, 1 h, 2 t, 3 l, 4 L, 5 j, 6 z, 7 hh, 8 ll
**
** hh et h : l'argument arrive en int (règle du C pour les "...")
** puis on le coupe en char / short avec un cast.
** t, l, j, z : 8 octets, comme un long.
** ll : long long.
*/
long long get_signed(struct block *curr, va_list *list)
{
    int mod = curr->len_mod;

    if (mod == 7)
        return (signed char)va_arg(*list, int);
    if (mod == 1)
        return (short)va_arg(*list, int);
    if (mod == 8)
        return va_arg(*list, long long);
    if (mod == 2 || mod == 3 || mod == 5 || mod == 6)
        return va_arg(*list, long);
    return va_arg(*list, int);
}

/*
** Même chose mais en non signé (pour %u %o %x %X).
*/
unsigned long long get_unsigned(struct block *curr, va_list *list)
{
    int mod = curr->len_mod;

    if (mod == 7)
        return (unsigned char)va_arg(*list, unsigned int);
    if (mod == 1)
        return (unsigned short)va_arg(*list, unsigned int);
    if (mod == 8)
        return va_arg(*list, unsigned long long);
    if (mod == 2 || mod == 3 || mod == 5 || mod == 6)
        return va_arg(*list, unsigned long);
    return va_arg(*list, unsigned int);
}

long double get_float(struct block *curr, va_list *list)
{
    if (curr->len_mod == 4)
        return va_arg(*list, long double);
    return (long double)va_arg(*list, double);
}
