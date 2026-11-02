/*
** EPITECH PROJECT, 2026
** printf
** File description:
** suport for the %n type spec
*/

#include "display.h"
#include <stdint.h>
#include <stddef.h>

static void store_h(struct block *curr, va_list *list)
{
    signed char *sc_ptr;
    short *s_ptr;

    if (curr->len_mod == 7) {
        sc_ptr = va_arg(*list, signed char *);
        *sc_ptr = (signed char)curr->count;
    } else {
        s_ptr = va_arg(*list, short *);
        *s_ptr = (short)curr->count;
    }
}

static void store_l(struct block *curr, va_list *list)
{
    long long *ll_ptr;
    long *l_ptr;

    if (curr->len_mod == 8) {
        ll_ptr = va_arg(*list, long long *);
        *ll_ptr = (long long)curr->count;
    } else {
        l_ptr = va_arg(*list, long *);
        *l_ptr = (long)curr->count;
    }
}

static void store_t(struct block *curr, va_list *list)
{
    ptrdiff_t *ptr = va_arg(*list, ptrdiff_t *);

    *ptr = (ptrdiff_t)curr->count;
}

static void store_j(struct block *curr, va_list *list)
{
    intmax_t *ptr = va_arg(*list, intmax_t *);

    *ptr = (intmax_t)curr->count;
}

static void store_z(struct block *curr, va_list *list)
{
    size_t *ptr = va_arg(*list, size_t *);

    *ptr = (size_t)curr->count;
}

void init_modifiers(struct mod modifiers[])
{
    modifiers[0] = (struct mod){1, store_h};
    modifiers[1] = (struct mod){2, store_t};
    modifiers[2] = (struct mod){3, store_l};
    modifiers[3] = (struct mod){5, store_j};
    modifiers[4] = (struct mod){6, store_z};
    modifiers[5] = (struct mod){7, store_h};
    modifiers[6] = (struct mod){8, store_l};
}

int return_number(struct block *curr, va_list *list)
{
    struct mod modifiers[7];
    unsigned int i = 0;
    int *ptr;

    init_modifiers(modifiers);
    while (i < 7) {
        if (curr->len_mod == modifiers[i].mod) {
            modifiers[i].func(curr, list);
            return 0;
        }
        i++;
    }
    ptr = va_arg(*list, int *);
    *ptr = curr->count;
    return 0;
}
