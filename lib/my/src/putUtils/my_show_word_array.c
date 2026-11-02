/*
** EPITECH PROJECT, 2026
** [NAME_OF_THE_PROJECT]
** File description:
** No file there, just an epitech header example.
** You can even have multiple lines if you want!
*/

#include "libmy.h"

int my_show_word_array(char *const *tab)
{
    for (int i = 0; tab[i] != 0; i++){
        my_putstr(tab[i]);
        my_putchar('\n');
    }
    return 0;
}
