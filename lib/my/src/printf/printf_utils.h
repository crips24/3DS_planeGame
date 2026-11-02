/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** Printf structures and other usefull stuff
*/

#ifndef PRINTF_UTILS_H
    #define PRINTF_UTILS_H
    #include <stdarg.h>
/*
 *
 * lenght modifier types :
 * 0: nothin
 * 1: h
 * 2: t
 * 3: l
 * 4: L
 * 5: j
 * 6: z
 * 7: hh
 * 8: ll
 *
 */
struct flag {
    int is_space;
    int is_plus;
    int is_minus;
    int is_zero;
    int is_diese;
};
struct block {
    int valid;
    int start_pos;
    int block_len;
    int count;
    struct flag flags;
    int width;
    int precision;
    int len_mod;
    char type;
};
int my_printf_parse(const char *str, va_list *list,
    int *idx, struct block *curr);
int display_block(struct block *curr, va_list *list);
#endif
