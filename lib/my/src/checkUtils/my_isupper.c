/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** checks if letter is uppercase
*/

#include "libmy/checkutils.h"

int my_isupper(char const c)
{
    if (!(c >= 'A' && c <= 'Z'))
        return 0;
    return 1;
}
