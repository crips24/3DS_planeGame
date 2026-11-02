/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** prints out a character in the console (stdout)
*/

#include <unistd.h>

int my_putchar(char c)
{
    return write(1, &c, 1);
}
