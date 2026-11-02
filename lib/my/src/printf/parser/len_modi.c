/*
** EPITECH PROJECT, 2026
** MY_PRINTF
** File description:
** Parser for my_printf project, parses length modifiers
*/

#include "libmy/checkutils.h"
#include "../printf_utils.h"
#include "libmy/computeutils.h"
#include "libmy/pututils.h"
#include "libmy/strutils.h"
#include <stdio.h>
#include <limits.h>

static int get_len_mod(const char *str, int idx)
{
    char *mods = "htlLjz";

    if (my_strncmp("hh", &str[idx], 2) == 0)
        return 7;
    if (my_strncmp("ll", &str[idx], 2) == 0)
        return 8;
    for (int i = 0; i < 6; i++)
        if (str[idx] == mods[i])
            return i + 1;
    return 0;
}

void len_mod(struct block *curr, const char *str, int *i)
{
    curr->len_mod = get_len_mod(str, *i);
    if (curr->len_mod == 7 || curr->len_mod == 8)
        *i += 2;
    else if (curr->len_mod != 0)
        *i += 1;
}
