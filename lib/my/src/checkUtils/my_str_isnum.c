/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** checks if str is only numbers
*/

#include "libmy/checkutils.h"

int my_str_isnum(char const *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (!((str[i] >= '0' && str[i] <= '9')))
            return 0;
    return 1;
}
