/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** merges two sorted linked lists and sorts the new one
*/

#include "libmy/listutils.h"
#include <stdlib.h>

void my_merge(linked_list_t **begin1, linked_list_t *begin2,
    int (*cmp)(void *, void *))
{
    my_concat_list(begin1, begin2);
    my_sort_list(begin1, cmp);
}
