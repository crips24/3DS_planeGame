/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** sorts a linked list using a funciton pointer
*/

#include "libmy/listutils.h"
#include <stdlib.h>

static void swape(linked_list_t **curr, int (*cmp)(void *, void *))
{
    void *temp;

    if (*curr && (*curr)->next && cmp((*curr)->data,
            (*curr)->next->data) > 0) {
        temp = (*curr)->data;
        (*curr)->data = (*curr)->next->data;
        (*curr)->next->data = temp;
    }
    if (*curr) {
        *curr = (*curr)->next;
    }
}

static void sorte(linked_list_t **begin, int (*cmp)(void *, void *), int len)
{
    linked_list_t *curr;

    if (begin == NULL || *begin == NULL)
        return;
    for (int i = 0; i < len - 1; i++) {
        curr = *begin;
        for (int j = 0; j < len - i - 1; j++) {
            swape(&curr, cmp);
        }
    }
}

void my_sort_list(linked_list_t **begin, int (*cmp)(void *, void *))
{
    int len = my_list_size(*begin);

    sorte(begin, cmp, len);
}
