/*
** EPITECH PROJECT, 2026
** MY_PRINTF
** File description:
** Parser for my_printf project, parses flags
*/

#include "libmy/checkutils.h"
#include "../printf_utils.h"
#include "libmy/computeutils.h"
#include "libmy/pututils.h"
#include "libmy/strutils.h"
#include <stdio.h>
#include <limits.h>

int is_flag(char c, struct block *curr)
{
    switch (c){
        case ' ':
            curr->flags.is_space = 1;
            return 1;
        case '+':
            curr->flags.is_plus = 1;
            return 1;
        case '-':
            curr->flags.is_minus = 1;
            return 1;
        case '0':
            curr->flags.is_zero = 1;
            return 1;
        case '#':
            curr->flags.is_diese = 1;
            return 1;
        default:
            return 0;
    }
}
