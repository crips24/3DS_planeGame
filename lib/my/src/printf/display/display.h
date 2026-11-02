/*
** EPITECH PROJECT, 2026
** PRINTF
** File description:
** prototypes des fonctions d'affichage de my_printf
*/

#ifndef DISPLAY_H
    #define DISPLAY_H
    #include <stdarg.h>
    #include "../printf_utils.h"

struct nbr_info {
    unsigned long long nb;
    char *base;
    char *prefix;
};

struct hexfloat {
    int sign;
    int special;
    int upper;
    unsigned int lead;
    unsigned long long frac;
    int nd;
    int exp;
};

struct functions {
    char c;
    int (*func)(struct block *curr, va_list *list);
};

struct scientific {
    long double nb;
    int precision;
    char *sign;
    int exponent;
};

struct mod {
    int mod;
    void (*func)(struct block *curr, va_list *list);
};

long long get_signed(struct block *curr, va_list *list);
unsigned long long get_unsigned(struct block *curr, va_list *list);

int display_int(struct block *curr, va_list *list);
int display_unsigned(struct block *curr, va_list *list);
int display_ptr(struct block *curr, va_list *list);

int display_char(struct block *curr, va_list *list);
int display_str(struct block *curr, va_list *list);
int display_skip(struct block *curr, va_list *list);

int pad(int n, char c);
int pad_left(struct block *curr, int len);
int pad_right(struct block *curr, int len);
int nbr_len(unsigned long long nb, unsigned long long base_len);
int print_nbr(struct block *curr, struct nbr_info *info);

long double normalize_float(struct scientific *number);
int print_special(long double nb, struct block *curr);
int display_float(struct block *curr, va_list *list);
int print_float_prefix(struct block *curr, int len, char *sign);
char *get_float_sign(struct block *curr, int negative);
int get_precision(struct block *curr);
long double get_float(struct block *curr, va_list *list);
int print_decimals(long double nb, int precision);
int my_put_float_integer(unsigned long long nb);
int display_scientific(struct block *curr, va_list *list);
int display_general(struct block *curr, va_list *list);
int display_hexfloat(struct block *curr, va_list *list);
int prepare_hexfloat(struct block *curr, struct hexfloat *h, char *sign);
int print_hexfloat(struct block *curr, struct hexfloat *h);
int return_number(struct block *curr, va_list *list);
#endif
