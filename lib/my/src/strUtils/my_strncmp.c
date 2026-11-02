/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** compares the n first bytes of two strings
*/

#include "libmy/strutils.h"

int my_strncmp(char const *s1, char const *s2, int n)
{
    int len1 = my_strlen(s1);
    int len2 = my_strlen(s2);

    for (int i = 0; i < len1 && i < len2 && i < n; i++)
        if (s1[i] - s2[i] != 0)
            return s1[i] - s2[i];
    return 0;
}
