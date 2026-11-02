/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** checks if str is lowercase
*/

#include "libmy/checkutils.h"

int my_str_islower(char const *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (!((str[i] >= 'a' && str[i] <= 'z')))
            return 0;
    return 1;
}
