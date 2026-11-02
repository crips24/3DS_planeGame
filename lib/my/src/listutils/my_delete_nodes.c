/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** Deletes nodes that return true when compared with cmp against data_ref
*/

#include "libmy/listutils.h"
#include <stdlib.h>

int my_delete_nodes(linked_list_t **begin, void const *data_ref,
    int (*cmp)(void *, void const *))
{
    linked_list_t **curr = begin;
    linked_list_t *to_free = *curr;

    while (*curr != NULL) {
        if (cmp((*curr)->data, data_ref) == 0) {
            to_free = *curr;
            *curr = (*curr)->next;
            free(to_free);
        } else {
            curr = &((*curr)->next);
        }
    }
    return (0);
}
