/*
** EPITECH PROJECT, 2026
** MY_PRINTF
** File description:
** tests unitaires des fonctions d'affichage (src/printf/display)
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdarg.h>
#include <stddef.h>
#include <limits.h>
#include <math.h>
#include "../src/printf/display/display.h"

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

static struct block new_block(char type, int len_mod)
{
    struct block curr = {0};

    curr.valid = 1;
    curr.precision = -1;
    curr.type = type;
    curr.len_mod = len_mod;
    return curr;
}

static int call(int (*fn)(struct block *, va_list *),
    struct block *curr, ...)
{
    va_list list;
    int ret;

    va_start(list, curr);
    ret = fn(curr, &list);
    va_end(list);
    return ret;
}

static long long call_signed(struct block *curr, ...)
{
    va_list list;
    long long ret;

    va_start(list, curr);
    ret = get_signed(curr, &list);
    va_end(list);
    return ret;
}

static unsigned long long call_unsigned(struct block *curr, ...)
{
    va_list list;
    unsigned long long ret;

    va_start(list, curr);
    ret = get_unsigned(curr, &list);
    va_end(list);
    return ret;
}

Test(get_signed, no_modifier)
{
    struct block b = new_block('d', 0);

    cr_assert_eq(call_signed(&b, -42), -42);
}

Test(get_signed, h)
{
    struct block b = new_block('d', 1);

    cr_assert_eq(call_signed(&b, 70000), 4464);
}

Test(get_signed, hh)
{
    struct block b = new_block('d', 7);

    cr_assert_eq(call_signed(&b, 200), -56);
}

Test(get_signed, l_t_j_z)
{
    struct block b = new_block('d', 3);

    cr_assert_eq(call_signed(&b, LONG_MIN), LONG_MIN);
    b.len_mod = 2;
    cr_assert_eq(call_signed(&b, (ptrdiff_t)-7), -7);
    b.len_mod = 5;
    cr_assert_eq(call_signed(&b, 3000000000L), 3000000000L);
    b.len_mod = 6;
    cr_assert_eq(call_signed(&b, (long)-9), -9);
}

Test(get_signed, ll)
{
    struct block b = new_block('d', 8);

    cr_assert_eq(call_signed(&b, LLONG_MIN), LLONG_MIN);
}

Test(get_unsigned, no_modifier)
{
    struct block b = new_block('u', 0);

    cr_assert_eq(call_unsigned(&b, -1), 4294967295ULL);
}

Test(get_unsigned, h)
{
    struct block b = new_block('u', 1);

    cr_assert_eq(call_unsigned(&b, 70000), 4464);
}

Test(get_unsigned, hh)
{
    struct block b = new_block('u', 7);

    cr_assert_eq(call_unsigned(&b, 300), 44);
}

Test(get_unsigned, l_t_j_z)
{
    struct block b = new_block('u', 3);

    cr_assert_eq(call_unsigned(&b, ULONG_MAX), ULONG_MAX);
    b.len_mod = 2;
    cr_assert_eq(call_unsigned(&b, (size_t)7), 7);
    b.len_mod = 5;
    cr_assert_eq(call_unsigned(&b, 5000000000UL), 5000000000UL);
    b.len_mod = 6;
    cr_assert_eq(call_unsigned(&b, (size_t)123), 123);
}

Test(get_unsigned, ll)
{
    struct block b = new_block('u', 8);

    cr_assert_eq(call_unsigned(&b, ULLONG_MAX), ULLONG_MAX);
}

Test(display_int, positive, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);

    cr_assert_eq(call(&display_int, &b, 42), 2);
    cr_assert_stdout_eq_str("42");
}

Test(display_int, negative, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);

    cr_assert_eq(call(&display_int, &b, -42), 3);
    cr_assert_stdout_eq_str("-42");
}

Test(display_int, plus_flag, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);

    b.flags.is_plus = 1;
    cr_assert_eq(call(&display_int, &b, 0), 2);
    cr_assert_stdout_eq_str("+0");
}

Test(display_int, space_flag, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);

    b.flags.is_space = 1;
    cr_assert_eq(call(&display_int, &b, 42), 3);
    cr_assert_stdout_eq_str(" 42");
}

Test(display_int, plus_wins_on_space, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);

    b.flags.is_plus = 1;
    b.flags.is_space = 1;
    cr_assert_eq(call(&display_int, &b, 42), 3);
    cr_assert_stdout_eq_str("+42");
}

Test(display_int, width, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);

    b.width = 6;
    b.flags.is_plus = 1;
    cr_assert_eq(call(&display_int, &b, 42), 6);
    cr_assert_stdout_eq_str("   +42");
}

Test(display_int, minus_flag, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);

    b.width = 6;
    b.flags.is_minus = 1;
    cr_assert_eq(call(&display_int, &b, -42), 6);
    cr_assert_stdout_eq_str("-42   ");
}

Test(display_int, llong_min, .init = redirect_all_std)
{
    struct block b = new_block('d', 8);

    cr_assert_eq(call(&display_int, &b, LLONG_MIN), 20);
    cr_assert_stdout_eq_str("-9223372036854775808");
}

Test(display_unsigned, bases, .init = redirect_all_std)
{
    struct block b = new_block('u', 0);
    int ret = call(&display_unsigned, &b, 255);

    b.type = 'o';
    ret += call(&display_unsigned, &b, 255);
    b.type = 'x';
    ret += call(&display_unsigned, &b, 255);
    b.type = 'X';
    ret += call(&display_unsigned, &b, 255);
    cr_assert_eq(ret, 10);
    cr_assert_stdout_eq_str("255377ffFF");
}

Test(display_unsigned, plus_ignored, .init = redirect_all_std)
{
    struct block b = new_block('u', 0);

    b.flags.is_plus = 1;
    b.flags.is_space = 1;
    cr_assert_eq(call(&display_unsigned, &b, 42), 2);
    cr_assert_stdout_eq_str("42");
}

Test(display_unsigned, width_and_minus, .init = redirect_all_std)
{
    struct block b = new_block('x', 0);
    int ret;

    b.width = 5;
    ret = call(&display_unsigned, &b, 255);
    b.flags.is_minus = 1;
    ret += call(&display_unsigned, &b, 255);
    cr_assert_eq(ret, 10);
    cr_assert_stdout_eq_str("   ffff   ");
}

Test(display_ptr, null, .init = redirect_all_std)
{
    struct block b = new_block('p', 0);

    cr_assert_eq(call(&display_ptr, &b, (void *)0), 5);
    cr_assert_stdout_eq_str("(nil)");
}

Test(display_ptr, address, .init = redirect_all_std)
{
    struct block b = new_block('p', 0);

    cr_assert_eq(call(&display_ptr, &b, (void *)0x2a), 4);
    cr_assert_stdout_eq_str("0x2a");
}

Test(display_ptr, width_and_minus, .init = redirect_all_std)
{
    struct block b = new_block('p', 0);
    int ret;

    b.width = 7;
    ret = call(&display_ptr, &b, (void *)0x2a);
    b.flags.is_minus = 1;
    ret += call(&display_ptr, &b, (void *)0);
    cr_assert_eq(ret, 14);
    cr_assert_stdout_eq_str("   0x2a(nil)  ");
}

Test(display_char, simple, .init = redirect_all_std)
{
    struct block b = new_block('c', 0);

    cr_assert_eq(call(&display_char, &b, 'A'), 1);
    cr_assert_stdout_eq_str("A");
}

Test(display_char, width_and_minus, .init = redirect_all_std)
{
    struct block b = new_block('c', 0);
    int ret;

    b.width = 3;
    ret = call(&display_char, &b, 'A');
    b.flags.is_minus = 1;
    ret += call(&display_char, &b, 'B');
    cr_assert_eq(ret, 6);
    cr_assert_stdout_eq_str("  AB  ");
}

Test(display_str, simple, .init = redirect_all_std)
{
    struct block b = new_block('s', 0);

    cr_assert_eq(call(&display_str, &b, "hello"), 5);
    cr_assert_stdout_eq_str("hello");
}

Test(display_str, null, .init = redirect_all_std)
{
    struct block b = new_block('s', 0);

    cr_assert_eq(call(&display_str, &b, (char *)0), 6);
    cr_assert_stdout_eq_str("(null)");
}

Test(display_str, width_and_minus, .init = redirect_all_std)
{
    struct block b = new_block('s', 0);
    int ret;

    b.width = 5;
    ret = call(&display_str, &b, "ab");
    b.flags.is_minus = 1;
    ret += call(&display_str, &b, "cd");
    cr_assert_eq(ret, 10);
    cr_assert_stdout_eq_str("   abcd   ");
}

Test(display_skip, n_consumes_pointer)
{
    struct block b = new_block('n', 0);
    int n = 0;

    cr_assert_eq(call(&display_skip, &b, &n), 0);
}

Test(display_skip, float_consumes_double)
{
    struct block b = new_block('f', 0);

    cr_assert_eq(call(&display_skip, &b, 1.5), 0);
}

Test(display_skip, long_double)
{
    struct block b = new_block('f', 4);

    cr_assert_eq(call(&display_skip, &b, (long double)1.5), 0);
}

Test(display_block, routing, .init = redirect_all_std)
{
    struct block b = new_block('i', 0);
    int ret = call(&display_block, &b, 1);

    b.type = 'x';
    ret += call(&display_block, &b, 10);
    b.type = 'c';
    ret += call(&display_block, &b, 'z');
    b.type = 's';
    ret += call(&display_block, &b, "s");
    b.type = 'p';
    ret += call(&display_block, &b, (void *)0);
    cr_assert_eq(ret, 9);
    cr_assert_stdout_eq_str("1azs(nil)");
}

Test(padding, nbr_len)
{
    cr_assert_eq(nbr_len(0, 10), 1);
    cr_assert_eq(nbr_len(9, 10), 1);
    cr_assert_eq(nbr_len(10, 10), 2);
    cr_assert_eq(nbr_len(255, 16), 2);
    cr_assert_eq(nbr_len(ULLONG_MAX, 10), 20);
}

Test(padding, pad_zero_or_negative, .init = redirect_all_std)
{
    cr_assert_eq(pad(0, ' '), 0);
    cr_assert_eq(pad(-3, ' '), 0);
    cr_assert_eq(pad(2, '*'), 2);
    cr_assert_stdout_eq_str("**");
}

Test(display_block, invalid_or_percent_does_nothing, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);
    int ret;

    b.valid = 0;
    ret = call(&display_block, &b, 42);
    b.valid = 1;
    b.type = 0;
    ret += call(&display_block, &b, 42);
    cr_assert_eq(ret, 0);
    cr_assert_stdout_eq_str("");
}

Test(display_unsigned, hash_flag, .init = redirect_all_std)
{
    struct block b = new_block('x', 0);
    int ret;

    b.flags.is_diese = 1;
    ret = call(&display_unsigned, &b, 255);
    b.type = 'X';
    ret += call(&display_unsigned, &b, 255);
    b.type = 'o';
    ret += call(&display_unsigned, &b, 8);
    ret += call(&display_unsigned, &b, 0);
    b.type = 'x';
    ret += call(&display_unsigned, &b, 0);
    cr_assert_eq(ret, 13);
    cr_assert_stdout_eq_str("0xff0XFF01000");
}

Test(display_unsigned, hash_octal_precision, .init = redirect_all_std)
{
    struct block b = new_block('o', 0);
    int ret;

    b.flags.is_diese = 1;
    b.precision = 0;
    ret = call(&display_unsigned, &b, 0);
    b.precision = 5;
    ret += call(&display_unsigned, &b, 8);
    cr_assert_eq(ret, 6);
    cr_assert_stdout_eq_str("000010");
}

Test(display_int, zero_flag, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);
    int ret;

    b.flags.is_zero = 1;
    b.width = 5;
    ret = call(&display_int, &b, -42);
    b.flags.is_plus = 1;
    ret += call(&display_int, &b, 42);
    cr_assert_eq(ret, 10);
    cr_assert_stdout_eq_str("-0042+0042");
}

Test(display_int, zero_flag_ignored, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);
    int ret;

    b.flags.is_zero = 1;
    b.flags.is_minus = 1;
    b.width = 4;
    ret = call(&display_int, &b, 42);
    b.flags.is_minus = 0;
    b.precision = 3;
    b.width = 5;
    ret += call(&display_int, &b, 42);
    b.precision = -1;
    b.width = 2;
    ret += call(&display_int, &b, 12345);
    cr_assert_eq(ret, 14);
    cr_assert_stdout_eq_str("42    04212345");
}

Test(display_int, precision, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);
    int ret;

    b.precision = 5;
    ret = call(&display_int, &b, -42);
    b.precision = 0;
    ret += call(&display_int, &b, 0);
    b.width = 3;
    ret += call(&display_int, &b, 0);
    cr_assert_eq(ret, 9);
    cr_assert_stdout_eq_str("-00042   ");
}

Test(display_unsigned, zero_flag_with_hash, .init = redirect_all_std)
{
    struct block b = new_block('x', 0);

    b.flags.is_diese = 1;
    b.flags.is_zero = 1;
    b.width = 8;
    cr_assert_eq(call(&display_unsigned, &b, 255), 8);
    cr_assert_stdout_eq_str("0x0000ff");
}

Test(display_str, precision, .init = redirect_all_std)
{
    struct block b = new_block('s', 0);
    int ret;

    b.precision = 3;
    ret = call(&display_str, &b, "abcdef");
    b.precision = 10;
    ret += call(&display_str, &b, "ab");
    b.precision = 2;
    b.width = 4;
    ret += call(&display_str, &b, "xyz");
    cr_assert_eq(ret, 9);
    cr_assert_stdout_eq_str("abcab  xy");
}

Test(display_str, null_with_precision, .init = redirect_all_std)
{
    struct block b = new_block('s', 0);
    int ret;

    b.precision = 3;
    ret = call(&display_str, &b, (char *)0);
    b.precision = 6;
    ret += call(&display_str, &b, (char *)0);
    cr_assert_eq(ret, 6);
    cr_assert_stdout_eq_str("(null)");
}

static long long sum_signed(struct block *curr, int n, ...)
{
    va_list list;
    long long sum = 0;

    va_start(list, n);
    for (int i = 0; i < n; i++)
        sum += get_signed(curr, &list);
    va_end(list);
    return sum;
}

static unsigned long long sum_unsigned(struct block *curr, int n, ...)
{
    va_list list;
    unsigned long long sum = 0;

    va_start(list, n);
    for (int i = 0; i < n; i++)
        sum += get_unsigned(curr, &list);
    va_end(list);
    return sum;
}

static int call_n(int (*fn)(struct block *, va_list *),
    struct block *curr, int n, ...)
{
    va_list list;
    int ret = 0;

    va_start(list, n);
    for (int i = 0; i < n; i++)
        ret += fn(curr, &list);
    va_end(list);
    return ret;
}

Test(get_signed, many_args)
{
    struct block b = new_block('d', 7);

    cr_assert_eq(sum_signed(&b, 6, 1, 1, 1, 1, 1, 1), 6);
    b.len_mod = 1;
    cr_assert_eq(sum_signed(&b, 6, 1, 1, 1, 1, 1, 1), 6);
    b.len_mod = 8;
    cr_assert_eq(sum_signed(&b, 6, 1LL, 1LL, 1LL, 1LL, 1LL, 1LL), 6);
    b.len_mod = 3;
    cr_assert_eq(sum_signed(&b, 6, 1L, 1L, 1L, 1L, 1L, 1L), 6);
    b.len_mod = 0;
    cr_assert_eq(sum_signed(&b, 6, 1, 1, 1, 1, 1, 1), 6);
}

Test(get_unsigned, many_args)
{
    struct block b = new_block('u', 7);

    cr_assert_eq(sum_unsigned(&b, 6, 1u, 1u, 1u, 1u, 1u, 1u), 6);
    b.len_mod = 1;
    cr_assert_eq(sum_unsigned(&b, 6, 1u, 1u, 1u, 1u, 1u, 1u), 6);
    b.len_mod = 8;
    cr_assert_eq(sum_unsigned(&b, 6, 1ULL, 1ULL, 1ULL, 1ULL, 1ULL, 1ULL), 6);
    b.len_mod = 3;
    cr_assert_eq(sum_unsigned(&b, 6, 1UL, 1UL, 1UL, 1UL, 1UL, 1UL), 6);
    b.len_mod = 0;
    cr_assert_eq(sum_unsigned(&b, 6, 1u, 1u, 1u, 1u, 1u, 1u), 6);
}

Test(display_char, many_args, .init = redirect_all_std)
{
    struct block b = new_block('c', 0);

    cr_assert_eq(call_n(&display_char, &b, 5, 'a', 'b', 'c', 'd', 'e'), 5);
    cr_assert_stdout_eq_str("abcde");
}

Test(display_str, many_args, .init = redirect_all_std)
{
    struct block b = new_block('s', 0);

    cr_assert_eq(call_n(&display_str, &b, 5, "a", "b", "c", "d", "e"), 5);
    cr_assert_stdout_eq_str("abcde");
}

Test(display_ptr, many_args, .init = redirect_all_std)
{
    struct block b = new_block('p', 0);
    void *n = 0;

    cr_assert_eq(call_n(&display_ptr, &b, 5, n, n, n, n, n), 25);
    cr_assert_stdout_eq_str("(nil)(nil)(nil)(nil)(nil)");
}

Test(display_skip, many_args)
{
    struct block b = new_block('n', 0);
    int x = 0;

    cr_assert_eq(call_n(&display_skip, &b, 5, &x, &x, &x, &x, &x), 0);
    b.type = 'f';
    cr_assert_eq(call_n(&display_skip, &b, 10, 1.0, 1.0, 1.0, 1.0, 1.0,
            1.0, 1.0, 1.0, 1.0, 1.0), 0);
}

Test(display_int, precision_zero_not_null, .init = redirect_all_std)
{
    struct block b = new_block('d', 0);

    b.precision = 0;
    cr_assert_eq(call(&display_int, &b, 7), 1);
    cr_assert_stdout_eq_str("7");
}

Test(display_hexfloat, basic, .init = redirect_all_std)
{
    struct block b = new_block('a', 0);
    int ret = call(&display_hexfloat, &b, 1.0);

    ret += call(&display_hexfloat, &b, 5e-324);
    ret += call(&display_hexfloat, &b, 0.0);
    ret += call(&display_hexfloat, &b, 0.5);
    ret += call(&display_hexfloat, &b, -0.0);
    b.type = 'A';
    ret += call(&display_hexfloat, &b, -255.0);
    cr_assert_eq(ret, 58);
    cr_assert_stdout_eq_str("0x1p+00x0.0000000000001p-10220x0p+00x1p-1"
        "-0x0p+0-0X1.FEP+7");
}

Test(display_hexfloat, inf_nan, .init = redirect_all_std)
{
    struct block b = new_block('a', 0);
    int ret = call(&display_hexfloat, &b, INFINITY);

    b.flags.is_minus = 1;
    b.width = 6;
    ret += call(&display_hexfloat, &b, NAN);
    b.type = 'A';
    ret += call(&display_hexfloat, &b, INFINITY);
    b.flags.is_minus = 0;
    ret += call(&display_hexfloat, &b, -NAN);
    cr_assert_eq(ret, 21);
    cr_assert_stdout_eq_str("infnan   INF     -NAN");
}

Test(display_hexfloat, sign_flags, .init = redirect_all_std)
{
    struct block b = new_block('a', 0);
    int ret;

    b.flags.is_plus = 1;
    ret = call(&display_hexfloat, &b, 1.0);
    ret += call(&display_hexfloat, &b, INFINITY);
    b.flags.is_plus = 0;
    b.flags.is_space = 1;
    ret += call(&display_hexfloat, &b, 1.0);
    ret += call(&display_hexfloat, &b, NAN);
    cr_assert_eq(ret, 22);
    cr_assert_stdout_eq_str("+0x1p+0+inf 0x1p+0 nan");
}

Test(display_hexfloat, hash_flag, .init = redirect_all_std)
{
    struct block b = new_block('a', 0);
    int ret;

    b.flags.is_diese = 1;
    ret = call(&display_hexfloat, &b, 1.0);
    b.precision = 0;
    ret += call(&display_hexfloat, &b, 1.0);
    cr_assert_eq(ret, 14);
    cr_assert_stdout_eq_str("0x1.p+00x1.p+0");
}

Test(display_hexfloat, precision_rounding, .init = redirect_all_std)
{
    struct block b = new_block('a', 0);
    int ret;

    b.precision = 0;
    ret = call(&display_hexfloat, &b, 1.5);
    ret += call(&display_hexfloat, &b, 2.5);
    ret += call(&display_hexfloat, &b, 1.75);
    b.precision = 1;
    ret += call(&display_hexfloat, &b, 1.03125);
    ret += call(&display_hexfloat, &b, 1.09375);
    cr_assert_eq(ret, 34);
    cr_assert_stdout_eq_str("0x2p+00x1p+10x2p+00x1.0p+00x1.2p+0");
}

Test(display_hexfloat, big_precision, .init = redirect_all_std)
{
    struct block b = new_block('a', 0);
    int ret;

    b.precision = 20;
    ret = call(&display_hexfloat, &b, 1.0);
    b.precision = 13;
    ret += call(&display_hexfloat, &b, 0.1);
    cr_assert_eq(ret, 47);
    cr_assert_stdout_eq_str("0x1.00000000000000000000p+0"
        "0x1.999999999999ap-4");
}

Test(display_hexfloat, width_and_zero, .init = redirect_all_std)
{
    struct block b = new_block('a', 0);
    int ret;

    b.flags.is_zero = 1;
    b.width = 15;
    ret = call(&display_hexfloat, &b, -1.0);
    b.flags.is_plus = 1;
    b.precision = 2;
    ret += call(&display_hexfloat, &b, -3.14);
    b.flags.is_zero = 0;
    b.flags.is_plus = 0;
    b.precision = -1;
    b.flags.is_minus = 1;
    b.width = 12;
    ret += call(&display_hexfloat, &b, 1.0);
    b.flags.is_minus = 0;
    b.type = 'A';
    ret += call(&display_hexfloat, &b, 1.0);
    cr_assert_eq(ret, 54);
    cr_assert_stdout_eq_str("-0x000000001p+0-0x000001.92p+1"
        "0x1p+0            0X1P+0");
}

Test(display_hexfloat, long_double, .init = redirect_all_std)
{
    struct block b = new_block('a', 4);
    int ret = call(&display_hexfloat, &b, (long double)1.0);

    ret += call(&display_hexfloat, &b, (long double)0.0);
    ret += call(&display_hexfloat, &b, (long double)INFINITY);
    ret += call(&display_hexfloat, &b, (long double)NAN);
    b.precision = 0;
    ret += call(&display_hexfloat, &b, (long double)1.9375);
    b.precision = 1;
    ret += call(&display_hexfloat, &b, (long double)1.97);
    b.precision = -1;
    b.type = 'A';
    ret += call(&display_hexfloat, &b, (long double)-0.1);
    cr_assert_eq(ret, 52);
    cr_assert_stdout_eq_str("0x8p-30x0p+0infnan0x1p+10xf.cp-3"
        "-0XC.CCCCCCCCCCCDP-7");
}

Test(display_hexfloat, many_args, .init = redirect_all_std)
{
    struct block b = new_block('a', 0);

    cr_assert_eq(call_n(&display_hexfloat, &b, 9, 1.0, 1.0, 1.0, 1.0,
            1.0, 1.0, 1.0, 1.0, 1.0), 54);
    cr_assert_stdout_eq_str("0x1p+00x1p+00x1p+00x1p+00x1p+00x1p+00x1p+0"
        "0x1p+00x1p+0");
}

Test(display_block, hexfloat_routing, .init = redirect_all_std)
{
    struct block b = new_block('a', 0);
    int ret = call(&display_block, &b, 1.0);

    b.type = 'A';
    ret += call(&display_block, &b, 1.0);
    cr_assert_eq(ret, 12);
    cr_assert_stdout_eq_str("0x1p+00X1P+0");
}

Test(display_hexfloat, zero_flag_ignored, .init = redirect_all_std)
{
    struct block b = new_block('a', 0);
    int ret;

    b.flags.is_zero = 1;
    b.flags.is_minus = 1;
    b.width = 8;
    ret = call(&display_hexfloat, &b, 1.0);
    b.flags.is_minus = 0;
    b.width = 3;
    ret += call(&display_hexfloat, &b, 1.0);
    cr_assert_eq(ret, 14);
    cr_assert_stdout_eq_str("0x1p+0  0x1p+0");
}

Test(display_block, unknown_type_and_n)
{
    struct block b = new_block('z', 0);
    int n = 0;

    cr_assert_eq(call(&display_block, &b, 1), -1);
    b.type = 'n';
    cr_assert_eq(call(&display_block, &b, &n), 0);
}
