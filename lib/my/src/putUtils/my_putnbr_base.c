/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** prints out a number in a certain base
*/

#include "libmy/pututils.h"
#include "libmy/strutils.h"

static void process(int nbr, char const *base, int len)
{
    if (nbr == 0)
        return;
    process(nbr / len, base, len);
    my_putchar(base[nbr % len]);
}

int my_putnbr_base(int nbr, char const *base)
{
    int len = my_strlen(base);

    if (nbr == 0)
        my_putchar('0');
    if (len == 0)
        return 1;
    if (my_str_isprintable(base) == 0)
        return 1;
    if (nbr < 0){
        nbr *= -1;
        my_putchar('-');
    }
    process(nbr, base, len);
    return 0;
}
