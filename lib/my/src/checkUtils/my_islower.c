/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** detects if a letter is lowercase
*/

#include "libmy/checkutils.h"

int my_islower(char const c)
{
    if (!((c >= 'a' && c <= 'z')))
        return 0;
    return 1;
}
