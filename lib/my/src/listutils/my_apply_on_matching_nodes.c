/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** applies a function *f on a node when the nodes data
** compared *cmp against data_ref returns true
*/

#include "libmy/listutils.h"
#include <stdio.h>

int my_apply_on_matching_nodes(linked_list_t *begin, int (*f)(void *),
    void const *data_ref, int(*cmp)(void *, void const *))
{
    linked_list_t *temp = begin;

    while (temp != NULL){
        if (cmp(temp->data, data_ref) == 0)
            f(temp->data);
        temp = temp->next;
    }
    return 0;
}
