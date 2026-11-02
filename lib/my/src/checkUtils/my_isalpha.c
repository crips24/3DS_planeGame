/*
** EPITECH PROJECT, 2026
** [NAME_OF_THE_PROJECT]
** File description:
** tests if a char is a letter
*/

#include "libmy/checkutils.h"

int my_isalpha(char const c)
{
    if (!((c >= 'a' && c <= 'z') ||
            (c >= 'A' && c <= 'Z')))
        return 0;
    return 1;
}
