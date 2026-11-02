/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** checks if str is only uppercase letters
*/

#include "libmy/checkutils.h"

int my_str_isupper(char const *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (!(str[i] >= 'A' && str[i] <= 'Z'))
            return 0;
    return 1;
}
