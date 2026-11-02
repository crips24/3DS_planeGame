/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** puts begin2 at the end of begin1
*/

#include <stdio.h>
#include "libmy/listutils.h"

void my_concat_list(linked_list_t **begin1, linked_list_t *begin2)
{
    linked_list_t *temp = NULL;

    if (begin1 == NULL)
        return;
    if (*begin1 == NULL) {
        *begin1 = begin2;
        return;
    }
    temp = *begin1;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = begin2;
}
