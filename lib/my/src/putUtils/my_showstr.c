/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** prints out a string showing each non printable characters
*/

#include "libmy/pututils.h"

void prefix_or_not(int i)
{
    if (i < 16){
        my_putstr("0");
    }
}

int my_showstr(char const *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (!(str[i] >= 32 && str[i] < 127)){
            my_putchar('\\');
            prefix_or_not(str[i]);
            my_putnbr_base(str[i], "0123456789abcdef");
        } else
            my_putchar(str[i]);
    return 0;
}
