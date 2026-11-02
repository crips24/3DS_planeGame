/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** compares two strings and returns the difference between them
** (if value is != 0 then strings aren't equal)
*/

#include "libmy/strutils.h"

int my_strcmp(char const *s1, char const *s2)
{
    int len1 = my_strlen(s1);
    int len2 = my_strlen(s2);

    for (int i = 0; i < len1 && i < len2; i++)
        if (s1[i] - s2[i] != 0)
            return s1[i] - s2[i];
    return 0;
}
