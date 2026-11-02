/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** changes a string to only have the capitals at the begining of words
*/

#include "libmy/strutils.h"
#include <stdio.h>

void my_upchar(char *c)
{
    if (*c >= 'a' && *c <= 'z')
        *c -= 32;
    return;
}

void my_lowchar(char *c)
{
    if (*c >= 'A' && *c <= 'Z')
        *c += 32;
    return;
}

int is_alphanum(char c)
{
    if ((c >= 'A' && c <= 'Z') ||
        (c >= 'a' && c <= 'z') ||
        (c >= '0' && c <= '9'))
        return 1;
    return 0;
}

char *my_strcapitalize(char *str)
{
    for (int i = 0; str[i] != '\0'; i++){
        if (i != 0 && is_alphanum(str[i]) && !is_alphanum(str[i - 1]))
            my_upchar(&str[i]);
        else
            my_lowchar(&str[i]);
        if (i == 0)
            my_upchar(&str[i]);
    }
    return str;
}
