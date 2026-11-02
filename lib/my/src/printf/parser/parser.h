/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** parser structure and other usefull stuff
*/

#ifndef PARSER_H
    #define PARSER_H
    #include <stdarg.h>
/*
 *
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
int is_flag(char c, struct block *curr);
void width(struct block *curr, const char *str, int *i, va_list *list);
void precision(struct block *curr, const char *str, int *i, va_list *list);
void len_mod(struct block *curr, const char *str, int *i);
void type(struct block *curr, const char *str, int *i);
#endif
