/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** largeur minimale (width) et flag '-' : ajoute les espaces
*/

#include "display.h"
#include "libmy/pututils.h"

int pad(int n, char c)
{
    int count = 0;

    while (count < n) {
        my_putchar(c);
        count++;
    }
    return count;
}

int pad_left(struct block *curr, int len)
{
    if (curr->flags.is_minus)
        return 0;
    return pad(curr->width - len, ' ');
}

int pad_right(struct block *curr, int len)
{
    if (!curr->flags.is_minus)
        return 0;
    return pad(curr->width - len, ' ');
}

int nbr_len(unsigned long long nb, unsigned long long base_len)
{
    int len = 1;

    while (nb >= base_len) {
        nb = nb / base_len;
        len++;
    }
    return len;
}
