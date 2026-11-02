/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** searches in a list using cmp to compare data_ref against the list's data
*/

#include "libmy/listutils.h"
#include <stdio.h>

linked_list_t *my_find_node(linked_list_t const *begin, void const *data_ref,
    int (*cmp)(void *, void const *))
{
    linked_list_t const *temp = begin;

    while (temp != NULL) {
        if (cmp(temp->data, data_ref) == 0)
            return ((linked_list_t *)temp);
        temp = temp->next;
    }
    return (NULL);
}
