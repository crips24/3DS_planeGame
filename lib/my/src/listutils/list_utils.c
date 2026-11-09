/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** adds a node to the begining of the list
*/

#include "libmy/listutils.h"
#include <stdlib.h>

int push_list(linked_list_t **list, void *data)
{
    linked_list_t *element;

    element = malloc(sizeof(*element));
    if (!element)
        return -84;
    element->data = data;
    element->next = *list;
    *list = element;
    return 1;
}

int append_list(linked_list_t **list, void *data)
{
    linked_list_t *temp = *list;
    linked_list_t *element;

    element = malloc(sizeof(*element));
    if (!element)
        return -84;
    element->data = data;
    element->next = NULL;
    while (temp->next != NULL){
        temp = temp->next;
    }
    temp->next = element;
    return 1;
}
