/*
** EPITECH PROJECT, 2026
** Libmy
** File description:
** print a number in stdout
*/

#include "libmy/pututils.h"

static int recursion_positive(int nb)
{
    int count = 0;

    if (nb < 10){
        my_putchar(nb + 48);
        return 1;
    }
    count += recursion_positive((int)(nb / 10));
    my_putchar((nb % 10) + 48);
    return count + 1;
}

static int recursion_negative(int nb)
{
    int count = 0;

    if (nb == 0){
        my_putchar(45);
        return 1;
    }
    if (nb == -2147483648){
        count += recursion_negative((int)(nb / 10) * -1);
        my_putchar(8 + 48);
    } else {
        if (nb < 0){
            nb = nb * -1;
        }
        count += recursion_negative((int)(nb / 10));
        my_putchar((nb % 10) + 48);
    }
    return count + 1;
}

int my_putnbr(int nb)
{
    int count = 0;

    if (nb < 0){
        count = recursion_negative(nb);
    } else {
        count = recursion_positive(nb);
    }
    return count;
}
