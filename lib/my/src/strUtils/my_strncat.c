/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** concatenates n characters of src to the end of dest
*/

#include "libmy/strutils.h"
#include <stdio.h>

char *my_strncat(char *dest, char const *src, int nb)
{
    int dest_len = my_strlen(dest);
    int src_len = my_strlen(src);

    if (dest == NULL || src == NULL || nb <= 0)
        return dest;
    for (int i = 0; i < src_len && i < nb; i++)
        dest[dest_len + i] = src[i];
    return dest;
}
