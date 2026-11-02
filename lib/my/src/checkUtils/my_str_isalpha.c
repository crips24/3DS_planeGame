/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** checks if str contains ONLY letters
*/

#include "libmy/checkutils.h"

int my_str_isalpha(char const *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (!((str[i] >= 'a' && str[i] <= 'z') ||
                (str[i] >= 'A' && str[i] <= 'Z')))
            return 0;
    return 1;
}
