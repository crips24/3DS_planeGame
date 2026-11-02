/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** affichage du texte : %c %s, et types pas encore faits
*/

#include "display.h"
#include "libmy/pututils.h"

static int put_nstr(char *str, int n)
{
    int count = 0;

    while (count < n) {
        my_putchar(str[count]);
        count++;
    }
    return count;
}

int display_char(struct block *curr, va_list *list)
{
    char c = (char)va_arg(*list, int);
    int count = pad_left(curr, 1);

    count += my_putchar(c);
    return count + pad_right(curr, 1);
}

/*
** my_putstr affiche déjà "(null)" si la chaîne est NULL.
*/
int display_str(struct block *curr, va_list *list)
{
    char *str = va_arg(*list, char *);
    int len;
    int count;

    if (str == 0 && curr->precision >= 0 && curr->precision < 6)
        str = "";
    if (str == 0)
        str = "(null)";
    len = my_strlen(str);
    if (curr->precision >= 0 && curr->precision < len)
        len = curr->precision;
    count = pad_left(curr, len);
    count += put_nstr(str, len);
    return count + pad_right(curr, len);
}

/*
** Types valides mais pas encore codés (%f %e %g %a %n).
** On n'affiche rien MAIS on consomme quand même l'argument,
** sinon tous les arguments suivants seraient décalés.
*/
int display_skip(struct block *curr, va_list *list)
{
    if (curr->type == 'n') {
        va_arg(*list, void *);
        return 0;
    }
    if (curr->len_mod == 4)
        va_arg(*list, long double);
    else
        va_arg(*list, double);
    return 0;
}

int my_put_float_integer(unsigned long long nb)
{
    int count = 0;

    if (nb >= 10)
        count += my_put_float_integer(nb / 10);
    count += my_putchar('0' + nb % 10);
    return count;
}
