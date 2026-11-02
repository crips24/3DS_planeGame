/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** Deletes the list, freeing from memory
*/

#include "libmy/listutils.h"
#include <stdlib.h>

int free_list(linked_list_t **begin)
{
    linked_list_t **curr = begin;
    linked_list_t *to_free = *curr;

    while (*curr != NULL) {
        to_free = *curr;
        *curr = (*curr)->next;
        free(to_free);
    }
    return (0);
}
