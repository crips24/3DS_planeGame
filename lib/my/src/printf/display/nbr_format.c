/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** precision, flag 0 et flag # pour les nombres
*/

#include "display.h"
#include "libmy/pututils.h"

static int get_digits(struct block *curr, struct nbr_info *info)
{
    if (curr->precision == 0 && info->nb == 0)
        return 0;
    return nbr_len(info->nb, my_strlen(info->base));
}

static int get_zeros(struct block *curr, struct nbr_info *info, int digits)
{
    int zeros = 0;

    if (curr->precision > digits)
        zeros = curr->precision - digits;
    if (curr->flags.is_diese && curr->type == 'o' && zeros == 0
        && !(info->nb == 0 && digits == 1))
        zeros = 1;
    return zeros;
}

static int use_zero_flag(struct block *curr)
{
    return curr->flags.is_zero && !curr->flags.is_minus
        && curr->precision < 0;
}

int print_nbr(struct block *curr, struct nbr_info *info)
{
    int digits = get_digits(curr, info);
    int zeros = get_zeros(curr, info, digits);
    int len = my_strlen(info->prefix) + zeros + digits;
    int count;

    if (use_zero_flag(curr) && curr->width > len) {
        zeros += curr->width - len;
        len = curr->width;
    }
    count = pad_left(curr, len);
    count += my_putstr(info->prefix);
    count += pad(zeros, '0');
    if (digits > 0)
        count += my_put_unsigned_base(info->nb, info->base);
    return count + pad_right(curr, len);
}
