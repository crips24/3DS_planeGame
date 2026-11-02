/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** turns all letters of a string into uppercase characters
*/

#include "libmy/strutils.h"

char *my_strupcase(char *str)
{
    for (int i = 0; i < my_strlen(str); i++)
        if (str[i] >= 'a' && str[i] <= 'z')
            str[i] -= 32;
    return str;
}
