/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** aiguillage : appelle la bonne fonction d'affichage selon le type
*/

#include "display.h"
#include <stddef.h>
#include <stdlib.h>

/*
** Appelée par parse() quand le bloc est valide.
** Regarde curr->type et appelle la fonction qui sait l'afficher.
** Renvoie le nombre de caractères affichés.
*/

static void setup(struct functions conversion[18])
{
    struct functions tmp[] = {
        {'d', display_int}, {'i', display_int},
        {'u', display_unsigned}, {'o', display_unsigned},
        {'x', display_unsigned}, {'X', display_unsigned},
        {'c', display_char}, {'s', display_str},
        {'p', display_ptr}, {'f', display_float},
        {'F', display_float}, {'e', display_scientific},
        {'E', display_scientific}, {'g', display_general},
        {'G', display_general}, {'a', display_hexfloat},
        {'A', display_hexfloat}, {'n', return_number}
    };
    int i = 0;

    while (i < 18) {
        conversion[i] = tmp[i];
        i++;
    }
}

int display_block(struct block *curr, va_list *list)
{
    struct functions conversion[18];
    int i = 0;

    setup(conversion);
    if (!curr->valid || !curr->type)
        return 0;
    while (i < 18) {
        if (conversion[i].c == curr->type)
            return conversion[i].func(curr, list);
        i++;
    }
    return -1;
}
