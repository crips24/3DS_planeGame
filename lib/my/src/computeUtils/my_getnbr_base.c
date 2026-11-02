/*
** EPITECH PROJECT, 2026
** LIBMY
** File description:
** GETNBRBASE
*/

#include <stdio.h>
#include "libmy.h"

static int get_char_index(char c, const char *str, int len)
{
    for (int i = 0; i < len; i++){
        if (c == str[i])
            return i;
    }
    return -42;
}

static int process(char const *str, char const *base, int len_base)
{
    int to_return = 0;
    int num_len = my_strlen(str);

    for (int i = num_len; i > 0; i--){
        if (get_char_index(str[i - 1], base, len_base) == -42)
            return 1;
        to_return += get_char_index(str[i - 1], base, len_base) *
            my_compute_power_rec(len_base, num_len - i);
    }
    return to_return;
}

int my_getnbr_base(char const *str, char const *base)
{
    int len = my_strlen(base);
    int mult = 1;
    int start_index = 0;

    if (str[0] == '-'){
        mult = -1;
        start_index = 1;
    }
    if (len == 0)
        return 0;
    if (my_str_isprintable(base) == 0)
        return 0;
    return process(&str[start_index], base, len) * mult;
}
