/*
** EPITECH PROJECT, 2026
** MY_PRINTF
** File description:
** Parser for my_printf project, parses precision
*/

#include "libmy/checkutils.h"
#include "../printf_utils.h"
#include "libmy/computeutils.h"
#include "libmy/pututils.h"
#include "libmy/strutils.h"
#include <stdio.h>
#include <limits.h>

void precision(struct block *curr, const char *str, int *i, va_list *list)
{
    if (str[*i] != '.')
        return;
    *i += 1;
    curr->precision = 0;
    if (str[*i] == '*') {
        *i += 1;
        curr->precision = va_arg(*list, int);
        if (curr->precision < 0)
            curr->precision = -1;
    }
    while (my_isnum(str[*i])) {
        if (curr->precision > (INT_MAX - (str[*i] - '0')) / 10) {
            curr->valid = 0;
            break;
        }
        curr->precision = curr->precision * 10 + (str[*i] - '0');
        *i += 1;
    }
}
