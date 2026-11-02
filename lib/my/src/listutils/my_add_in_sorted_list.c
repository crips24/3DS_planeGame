/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** adds a node in a sorted list then sorts the new list using *cmp
*/

#include "libmy/listutils.h"
#include <stdlib.h>

void my_add_in_sorted_list(linked_list_t **begin, void *data,
    int (*cmp)(void *, void *))
{
    push_list(begin, data);
    my_sort_list(begin, cmp);
}
