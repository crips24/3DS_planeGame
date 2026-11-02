/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** returns the linked list's size
*/

#include "libmy/listutils.h"
#include <unistd.h>

union tomfoolery
{
    const linked_list_t *cptr;
    linked_list_t *ptr;
};

int my_list_size(linked_list_t const *begin)
{
    int ocunt = 0;
    union tomfoolery test;
    linked_list_t *temp;

    test.cptr = begin;
    temp = test.ptr;
    while (temp != NULL){
        ocunt++;
        temp = temp->next;
    }
    return ocunt;
}
