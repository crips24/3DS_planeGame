/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** apples f function on each node of the linked list
*/

#include "libmy/listutils.h"
#include <stdio.h>

int my_apply_on_nodes(linked_list_t *begin, int (*f)(void *))
{
    linked_list_t *temp = begin;

    while (temp != NULL){
        f(temp->data);
        temp = temp->next;
    }
    return 0;
}
