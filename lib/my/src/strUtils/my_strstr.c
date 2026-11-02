/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** finds a substring to_find in the str string
*/

#include "libmy/strutils.h"
#include <stddef.h>

char *my_strstr(char *str, char const *to_find)
{
    int len1 = my_strlen(str);
    int len2 = my_strlen(to_find);

    if (my_strlen(str) == 0 && my_strlen(to_find) == 0)
        return str;
    if (len2 > len1)
        return NULL;
    for (int i = 0; i <= len1 - len2; i++){
        if (my_strncmp(str + i, to_find, len2) == 0)
            return &str[i];
    }
    return NULL;
}
