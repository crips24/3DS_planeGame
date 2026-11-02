/*
** EPITECH PROJECT, 2026
** MY_PRINTF
** File description:
** Parser for my_printf project
*/

#include "libmy/checkutils.h"
#include "printf_utils.h"
#include "libmy/computeutils.h"
#include "libmy/pututils.h"
#include "libmy/strutils.h"
#include <stdio.h>
#include <limits.h>
#include "parser/parser.h"

static void init(struct block *bloc)
{
    bloc->valid = 1;
    bloc->start_pos = 0;
    bloc->block_len = 0;
    bloc->flags.is_space = 0;
    bloc->flags.is_plus = 0;
    bloc->flags.is_minus = 0;
    bloc->flags.is_zero = 0;
    bloc->flags.is_diese = 0;
    bloc->width = 0;
    bloc->precision = -1;
    bloc->len_mod = 0;
    bloc->type = 0;
}

static int is_integer_type(char type)
{
    switch (type) {
        case 'd':
        case 'i':
        case 'o':
        case 'u':
        case 'x':
        case 'X':
        case 'n':
            return 1;
        default:
            return 0;
    }
}

static int is_float_type(char type)
{
    switch (type) {
        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
        case 'a':
        case 'A':
            return 1;
        default:
            return 0;
    }
}

static void valid(struct block *curr)
{
    int mod = curr->len_mod;

    if (is_integer_type(curr->type)){
        curr->valid = mod != 4;
        return;
    }
    if (is_float_type(curr->type)){
        curr->valid = mod == 0 || mod == 3 || mod == 4;
        return;
    }
    if (curr->type == 'c' || curr->type == 's'){
        curr->valid = mod == 0 || mod == 3;
        return;
    }
    if (curr->type == 'p'){
        curr->valid = mod == 0;
        return;
    }
    curr->valid = 0;
}

int my_printf_parse(const char *str, va_list *list,
    int *idx, struct block *curr)
{
    int i = *idx + 1;

    init(curr);
    curr->start_pos = *idx;
    if (str[i] == '%') {
        *idx = i;
        return my_putchar('%');
    }
    while (is_flag(str[i], curr))
        i++;
    width(curr, str, &i, list);
    precision(curr, str, &i, list);
    len_mod(curr, str, &i);
    type(curr, str, &i);
    valid(curr);
    if (!curr->valid)
        return my_putchar('%');
    *idx = i;
    return 0;
}
