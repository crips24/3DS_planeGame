/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** prints out a whole string
*/

#include "libmy/pututils.h"

int my_putstr(char const *str)
{
    int count = 0;
    int curr = 0;

    if (str == 0)
        str = "(null)\0";
    for (int i = 0; str[i] != '\0'; i++){
        curr = my_putchar(str[i]);
        if (curr == -1){
            return -1;
        } else {
            count++;
        }
    }
    return count;
}
