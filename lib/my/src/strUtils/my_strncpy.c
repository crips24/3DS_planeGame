/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** copies n bytes from src to dest.
*/

#include "libmy/strutils.h"

char *my_strncpy(char *dest, char const *src, int n)
{
    int len = my_strlen(src);

    for (int i = 0; i < n; i++)
        dest[i] = src[i];
    if (n > len)
        dest[len] = '\0';
    return dest;
}
