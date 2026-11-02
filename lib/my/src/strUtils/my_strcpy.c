/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** copies src to dest
*/

#include "libmy/strutils.h"

char *my_strcpy(char *dest, char const *src)
{
    for (int i = 0; i < my_strlen(src) + 1; i++)
        dest[i] = src[i];
    return dest;
}
