/*
** EPITECH PROJECT, 2026
** [NAME_OF_THE_PROJECT]
** File description:
** No file there, just an epitech header example.
** You can even have multiple lines if you want!
*/

#include "libmy.h"
#include <stdlib.h>

char *my_strdup(char const *src)
{
    char *delivery = malloc(sizeof(char) * (my_strlen(src) + 1));

    if (delivery == NULL)
        return NULL;
    my_strcpy(delivery, src);
    return delivery;
}
