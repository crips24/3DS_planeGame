/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** affichage des nombres : %d %i %u %o %x %X %p
*/

#include "display.h"
#include "libmy/pututils.h"

static char *get_sign(struct block *curr, int negative)
{
    if (negative)
        return "-";
    if (curr->flags.is_plus)
        return "+";
    if (curr->flags.is_space)
        return " ";
    return "";
}

static char *get_base(char type)
{
    if (type == 'o')
        return "01234567";
    if (type == 'x')
        return "0123456789abcdef";
    if (type == 'X')
        return "0123456789ABCDEF";
    return "0123456789";
}

/*
** %d %i : on affiche le '-' à part, puis le nombre en positif.
** On passe par un unsigned pour que LLONG_MIN marche aussi
** (son opposé ne rentre pas dans un long long).
*/
int display_int(struct block *curr, va_list *list)
{
    long long nb = get_signed(curr, list);
    struct nbr_info info = {nb, "0123456789", ""};

    if (nb < 0)
        info.nb = 0 - info.nb;
    info.prefix = get_sign(curr, nb < 0);
    return print_nbr(curr, &info);
}

/*
** %u %o %x %X : même nombre, base différente selon la lettre.
*/
int display_unsigned(struct block *curr, va_list *list)
{
    struct nbr_info info = {get_unsigned(curr, list),
        get_base(curr->type), ""};

    if (curr->flags.is_diese && info.nb != 0 && curr->type == 'x')
        info.prefix = "0x";
    if (curr->flags.is_diese && info.nb != 0 && curr->type == 'X')
        info.prefix = "0X";
    return print_nbr(curr, &info);
}

/*
** %p : adresse en hexa précédée de "0x", ou "(nil)" si NULL
** (comme le printf de la glibc).
*/
int display_ptr(struct block *curr, va_list *list)
{
    void *ptr = va_arg(*list, void *);
    unsigned long addr = (unsigned long)ptr;
    int len = 5;
    int count;

    if (ptr != 0)
        len = 2 + nbr_len(addr, 16);
    count = pad_left(curr, len);
    if (ptr == 0) {
        count += my_putstr("(nil)");
    } else {
        count += my_putstr("0x");
        count += my_put_unsigned_base(addr, "0123456789abcdef");
    }
    return count + pad_right(curr, len);
}
