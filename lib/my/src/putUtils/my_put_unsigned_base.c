/*
** EPITECH PROJECT, 2026
** LIBMY
** File description:
** affiche un nombre non signé dans une base donnée
*/

#include "libmy/pututils.h"

/*
** Affiche nb dans la base donnée (ex: "0123456789abcdef").
** On affiche d'abord les chiffres de gauche (appel récursif),
** puis le dernier chiffre (nb % len).
** Renvoie le nombre de chiffres affichés.
*/
int my_put_unsigned_base(unsigned long long nb, char const *base)
{
    unsigned long long len = my_strlen(base);
    int count = 0;

    if (nb >= len)
        count = my_put_unsigned_base(nb / len, base);
    my_putchar(base[nb % len]);
    return count + 1;
}
