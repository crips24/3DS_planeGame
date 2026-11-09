/*
** EPITECH PROJECT, 2026
** LIBMY
** File description:
** prototype de my_printf
*/

#include <stdarg.h>
#include <stdio.h>

#ifndef PRINTF_H
    #define PRINTF_H
int my_printf(const char *str, ...);
int my_vprintf(const char *str, va_list list);
#endif
