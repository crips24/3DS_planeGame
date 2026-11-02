/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** checks if char is a printable character
*/

#include "libmy/checkutils.h"

int my_isprintable(char const c)
{
    if ((c <= 31 || c >= 127))
        return 0;
    return 1;
}
