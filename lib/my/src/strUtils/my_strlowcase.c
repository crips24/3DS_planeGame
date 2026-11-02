/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** turns all chars of a string into lowercase chars
*/

#include "libmy/strutils.h"

char *my_strlowcase(char *str)
{
    for (int i = 0; i < my_strlen(str); i++)
        if (str[i] >= 'A' && str[i] <= 'Z')
            str[i] += 32;
    return str;
}
