/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** detects if a char is a number
*/

#include "libmy/checkutils.h"

int my_isnum(char const c)
{
    if (!((c >= '0' && c <= '9')))
        return 0;
    return 1;
}
