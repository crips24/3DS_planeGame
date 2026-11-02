/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** returns length of a string
*/

#include <stddef.h>

int my_strlen(char const *str)
{
    int count = 0;

    if (str == NULL)
        return 0;
    for (int i = 0; str[i] != '\0'; i++){
        count++;
    }
    return count;
}
