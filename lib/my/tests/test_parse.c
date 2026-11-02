/*
** EPITECH PROJECT, 2026
** MY_PRINTF
** File description:
** tests for parser for my_printf project
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdarg.h>
#include <string.h>
#include "../src/printf/printf_utils.h"
#include <stdint.h>

static struct block parsed;

static struct block *get_parsed(void)
{
    return &parsed;
}

static int call_parse(const char *str, int *idx, ...)
{
    va_list list;
    int ret;

    va_start(list, idx);
    ret = my_printf_parse(str, &list, idx, &parsed);
    va_end(list);
    return ret;
}

Test(my_printf_parse, test01)
{
    int idx = 0;

    call_parse("%d", &idx, 42);
    cr_assert_eq(get_parsed()->valid, 1);
    cr_assert_eq(get_parsed()->type, 'd');
    cr_assert_eq(get_parsed()->width, 0);
    cr_assert_eq(get_parsed()->precision, -1);
    cr_assert_eq(get_parsed()->len_mod, 0);
    cr_assert_eq(idx, 1);
    cr_assert_eq(get_parsed()->start_pos, 0);
    cr_assert_eq(get_parsed()->block_len, 2);
}

Test(my_printf_parse, test02)
{
    int idx = 0;

    call_parse("%s", &idx, "hello");
    cr_assert_eq(get_parsed()->valid, 1);
    cr_assert_eq(get_parsed()->type, 's');
    cr_assert_eq(idx, 1);
}

Test(my_printf_parse, test03)
{
    int idx = 0;

    call_parse("%c", &idx, 'A');
    cr_assert_eq(get_parsed()->valid, 1);
    cr_assert_eq(get_parsed()->type, 'c');
    cr_assert_eq(idx, 1);
}

Test(my_printf_parse, test04)
{
    int idx = 0;

    call_parse("%+d", &idx, 42);
    cr_assert_eq(get_parsed()->flags.is_plus, 1);
    cr_assert_eq(get_parsed()->flags.is_space, 0);
    cr_assert_eq(get_parsed()->type, 'd');
}

Test(my_printf_parse, test05)
{
    int idx = 0;

    call_parse("% d", &idx, 42);
    cr_assert_eq(get_parsed()->flags.is_space, 1);
    cr_assert_eq(get_parsed()->flags.is_plus, 0);
}

Test(my_printf_parse, test06)
{
    int idx = 0;

    call_parse("%-d", &idx, 42);
    cr_assert_eq(get_parsed()->flags.is_minus, 1);
}

Test(my_printf_parse, test07)
{
    int idx = 0;

    call_parse("%0d", &idx, 42);
    cr_assert_eq(get_parsed()->flags.is_zero, 1);
}

Test(my_printf_parse, test08)
{
    int idx = 0;

    call_parse("%#x", &idx, 42);
    cr_assert_eq(get_parsed()->flags.is_diese, 1);
}

Test(my_printf_parse, test09)
{
    int idx = 0;

    call_parse("%-+#0d", &idx, 42);
    cr_assert_eq(get_parsed()->flags.is_minus, 1);
    cr_assert_eq(get_parsed()->flags.is_plus, 1);
    cr_assert_eq(get_parsed()->flags.is_diese, 1);
    cr_assert_eq(get_parsed()->flags.is_zero, 1);
}

Test(my_printf_parse, test10)
{
    int idx = 0;

    call_parse("%10d", &idx, 42);
    cr_assert_eq(get_parsed()->width, 10);
    cr_assert_eq(get_parsed()->type, 'd');
}

Test(my_printf_parse, test11)
{
    int idx = 0;

    call_parse("%08d", &idx, 42);
    cr_assert_eq(get_parsed()->width, 8);
    cr_assert_eq(get_parsed()->flags.is_zero, 1);
}

Test(my_printf_parse, test12)
{
    int idx = 0;

    call_parse("%*d", &idx, 12, 42);
    cr_assert_eq(get_parsed()->width, 12);
    cr_assert_eq(get_parsed()->type, 'd');
}

Test(my_printf_parse, test13)
{
    int idx = 0;

    call_parse("%*d", &idx, -12, 42);
    cr_assert_eq(get_parsed()->width, 12);
    cr_assert_eq(get_parsed()->flags.is_minus, 1);
}

Test(my_printf_parse, test14)
{
    int idx = 0;

    call_parse("%.5d", &idx, 42);
    cr_assert_eq(get_parsed()->precision, 5);
}

Test(my_printf_parse, test37)
{
    int idx = 0;

    call_parse("%.0d", &idx, 42);
    cr_assert_eq(get_parsed()->precision, 0);
}

Test(my_printf_parse, test15)
{
    int idx = 0;

    call_parse("%.d", &idx, 42);
    cr_assert_eq(get_parsed()->precision, 0);
}

Test(my_printf_parse, test16)
{
    int idx = 0;

    call_parse("%.*d", &idx, 5, 42);
    cr_assert_eq(get_parsed()->precision, 5);
}

Test(my_printf_parse, test17)
{
    int idx = 0;

    call_parse("%.*d", &idx, -5, 42);
    cr_assert_eq(get_parsed()->precision, -1);
}

Test(my_printf_parse, test18)
{
    int idx = 0;

    call_parse("%*.*f", &idx, 10, 3, 3.14);
    cr_assert_eq(get_parsed()->width, 10);
    cr_assert_eq(get_parsed()->precision, 3);
    cr_assert_eq(get_parsed()->type, 'f');
}

Test(my_printf_parse, test19)
{
    int idx = 0;

    call_parse("%hd", &idx, 42);
    cr_assert_eq(get_parsed()->len_mod, 1);
    cr_assert_eq(get_parsed()->type, 'd');
}

Test(my_printf_parse, test20)
{
    int idx = 0;

    call_parse("%ld", &idx, 42L);
    cr_assert_eq(get_parsed()->len_mod, 3);
}

Test(my_printf_parse, test21)
{
    int idx = 0;

    call_parse("%lld", &idx, 42LL);
    cr_assert_eq(get_parsed()->len_mod, 8);
}

Test(my_printf_parse, test22)
{
    int idx = 0;

    call_parse("%hhd", &idx, 42);
    cr_assert_eq(get_parsed()->len_mod, 7);
}

Test(my_printf_parse, test23)
{
    int idx = 0;

    call_parse("%Lf", &idx, (long double)3.14);
    cr_assert_eq(get_parsed()->len_mod, 4);
    cr_assert_eq(get_parsed()->type, 'f');
}

Test(my_printf_parse, test24)
{
    int idx = 0;

    call_parse("%zd", &idx, (size_t)42);
    cr_assert_eq(get_parsed()->len_mod, 6);
}

Test(my_printf_parse, test25)
{
    int idx = 0;

    call_parse("%jd", &idx, (intmax_t)42);
    cr_assert_eq(get_parsed()->len_mod, 5);
}

Test(my_printf_parse, test26)
{
    int idx = 0;

    call_parse("%+#08.5lld", &idx, 42LL);
    cr_assert_eq(get_parsed()->flags.is_plus, 1);
    cr_assert_eq(get_parsed()->flags.is_diese, 1);
    cr_assert_eq(get_parsed()->flags.is_zero, 1);
    cr_assert_eq(get_parsed()->width, 8);
    cr_assert_eq(get_parsed()->precision, 5);
    cr_assert_eq(get_parsed()->len_mod, 8);
    cr_assert_eq(get_parsed()->type, 'd');
}

Test(my_printf_parse, test27)
{
    int idx = 0;

    call_parse("%-10.3f", &idx, 3.14);
    cr_assert_eq(get_parsed()->flags.is_minus, 1);
    cr_assert_eq(get_parsed()->width, 10);
    cr_assert_eq(get_parsed()->precision, 3);
    cr_assert_eq(get_parsed()->type, 'f');
}

Test(my_printf_parse, test28)
{
    int idx = 6;

    call_parse("Hello %10d World", &idx, 42);
    cr_assert_eq(idx, 9);
    cr_assert_eq(get_parsed()->start_pos, 6);
    cr_assert_eq(get_parsed()->block_len, 4);
}

Test(my_printf_parse, test29)
{
    int idx = 0;

    call_parse("%#08.3lld", &idx, 42LL);
    cr_assert_eq(idx, 8);
    cr_assert_eq(get_parsed()->block_len, 9);
}

Test(my_printf_parse, test30)
{
    int idx = 0;

    cr_redirect_stdout();
    call_parse("%q", &idx);
    cr_assert_stdout_eq_str("%");
    cr_assert_eq(idx, 0);
}

Test(my_printf_parse, test31)
{
    int idx = 0;

    cr_redirect_stdout();
    call_parse("%Ld", &idx);
    cr_assert_stdout_eq_str("%");
    cr_assert_eq(idx, 0);
}

Test(my_printf_parse, test32)
{
    int idx = 0;

    cr_redirect_stdout();
    call_parse("%llf", &idx);
    cr_assert_stdout_eq_str("%");
    cr_assert_eq(idx, 0);
}

Test(my_printf_parse, test33)
{
    int idx = 0;

    cr_redirect_stdout();
    call_parse("%lp", &idx);
    cr_assert_stdout_eq_str("%");
    cr_assert_eq(idx, 0);
}

Test(my_printf_parse, test34)
{
    int idx = 0;

    cr_redirect_stdout();
    call_parse("%5.2.3d", &idx);
    cr_assert_stdout_eq_str("%");
    cr_assert_eq(idx, 0);
}

Test(my_printf_parse, test35)
{
    int idx = 0;

    cr_redirect_stdout();
    call_parse("%5+d", &idx);
    cr_assert_stdout_eq_str("%");
    cr_assert_eq(idx, 0);
}

Test(my_printf_parse, test36)
{
    int idx = 0;

    cr_redirect_stdout();
    call_parse("%%", &idx);
    cr_assert_stdout_eq_str("%");
    cr_assert_eq(idx, 1);
}

Test(my_printf_parse, test38)
{
    int idx = 0;

    cr_redirect_stdout();
    call_parse("%.1234567834590q", &idx);
    cr_assert_stdout_eq_str("%");
    cr_assert_eq(idx, 0);
}


Test(my_printf_parse, test39)
{
    int idx = 0;
    int test = 2;

    cr_redirect_stdout();
    call_parse("%*q",&test, &idx);
    cr_assert_stdout_eq_str("%");
    cr_assert_eq(idx, 0);
}

Test(my_printf_parse, test40)
{
    int idx = 0;

    cr_redirect_stdout();
    call_parse("%1234574654569012d",&idx ,4);
    cr_assert_eq(get_parsed()->valid, 0);
    cr_assert_eq(idx, 0);
}
