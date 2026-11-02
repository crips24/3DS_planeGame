/*
** EPITECH PROJECT, 2026
** MY_PRINTF
** File description:
** Parser for my_printf project, parses types
*/

#include "libmy/checkutils.h"
#include "../printf_utils.h"
#include "libmy/computeutils.h"
#include "libmy/pututils.h"
#include "libmy/strutils.h"
#include <stdio.h>
#include <limits.h>

static int get_type_specifier(const char *str, int idx)
{
    char *mods = "ufFixedAXonEGgcaps";

    for (int i = 0; i < my_strlen(mods); i++){
        if (str[idx] == mods[i])
            return mods[i];
    }
    return 0;
}

void type(struct block *curr, const char *str, int *i)
{
    curr->type = get_type_specifier(str, *i);
    if (curr->type == 0)
        curr->valid = 0;
    curr->block_len = *i - curr->start_pos + 1;
}
