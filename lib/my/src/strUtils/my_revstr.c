/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** reverses a string
*/

#include "libmy/strutils.h"

char *my_revstr(char *str)
{
    char temp;

    for (int i = 0; i < my_strlen(str) / 2; i++){
        temp = str[my_strlen(str) - 1 - i];
        str[my_strlen(str) - 1 - i] = str[i];
        str[i] = temp;
    }
    return str;
}
