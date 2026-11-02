/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** the printf function but homemade
*/

#include "printf_utils.h"
#include "libmy/strutils.h"
#include "libmy/pututils.h"
#include <stdarg.h>
#include <stdio.h>

int my_printf(const char *str, ...)
{
    int count = 0;
    int len = my_strlen(str);
    va_list list;
    struct block curr;

    va_start(list, str);
    for (int i = 0; i < len; i++) {
        curr.count = count;
        if (str[i] == '%' && str[i + 1] != '\0') {
            count += my_printf_parse(str, &list, &i, &curr);
            count += display_block(&curr, &list);
        } else {
            my_putchar(str[i]);
            count++;
        }
    }
    va_end(list);
    return count;
}
