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
    element->data = data;
    element->next = *list;
    *list = element;
}

int append_list(linked_list_t **list, void *data)
{
    linked_list_t *temp = *list;
    linked_list_t *element;

    element = malloc(sizeof(*element));
    element->data = data;
    element->next = NULL;
    while (temp->next != NULL){
        temp = temp->next;
    }
    temp->next = element;
}
