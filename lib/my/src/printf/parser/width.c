/*
** EPITECH PROJECT, 2026
** MY_PRINTF
** File description:
** Parser for my_printf project, parses minimum width
*/

#include "libmy/checkutils.h"
#include "../printf_utils.h"
#include "libmy/computeutils.h"
#include "libmy/pututils.h"
#include "libmy/strutils.h"
#include <stdio.h>
#include <limits.h>

void width(struct block *curr, const char *str, int *i, va_list *list)
{
    if (str[*i] == '*') {
        curr->width = va_arg(*list, int);
        *i += 1;
        if (curr->width < 0) {
            curr->flags.is_minus = 1;
            curr->width = -curr->width;
        }
    }
    while (my_isnum(str[*i])) {
        if (curr->width > (INT_MAX - (str[*i] - '0')) / 10) {
            curr->valid = 0;
            break;
        }
        curr->width = curr->width * 10 + (str[*i] - '0');
        *i += 1;
    }
}
