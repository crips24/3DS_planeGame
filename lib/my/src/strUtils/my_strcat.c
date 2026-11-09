/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** concatenates src to the end of world
*/

#include "libmy/strutils.h"
#include <stdio.h>

char *my_strcat(char *dest, char const *src)
{
    int dest_len = my_strlen(dest);
    int src_len = my_strlen(src);

    if (dest == NULL)
        return dest;
    for (int i = 0; i < src_len; i++)
        dest[dest_len + i] = src[i];
    dest[dest_len + src_len] = '\0';
    return dest;
}
