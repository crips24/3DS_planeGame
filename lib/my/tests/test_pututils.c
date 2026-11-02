/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** Tests for all of the pututils functions
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include "../include/libmy.h"



Test(my_putchar, test1, .init = cr_redirect_stdout)
{
    my_putchar('4');
    cr_assert_stdout_eq_str("4");
}

Test(my_putnbr, test1, .init = cr_redirect_stdout)
{
    my_putnbr(4);
    cr_assert_stdout_eq_str("4");
}

Test(my_putnbr, test2, .init = cr_redirect_stdout)
{
    my_putnbr(2147483647);
    cr_assert_stdout_eq_str("2147483647");
}

Test(my_putnbr, test3, .init = cr_redirect_stdout)
{
    my_putnbr(-4);
    cr_assert_stdout_eq_str("-4");
}

Test(my_putnbr, test4, .init = cr_redirect_stdout)
{
    my_putnbr(-2147483648);
    cr_assert_stdout_eq_str("-2147483648");
}

Test(my_showstr, test1, .init = cr_redirect_stdout)
{
    char test[6] = "test ";

    test[4]=16;
    my_showstr(test);
    cr_assert_stdout_eq_str("test\\10");
}

Test(my_showstr, test2, .init = cr_redirect_stdout)
{
    my_showstr("test\n");
    cr_assert_stdout_eq_str("test\\0a");
}

Test(my_showstr, test3, .init = cr_redirect_stdout)
{
    char test[6] = "test ";

    test[4]=127;
    my_showstr(test);
    cr_assert_stdout_eq_str("test\\7f");
}

Test(my_putstr, test1, .init = cr_redirect_stdout)
{
    my_putstr("test");
    cr_assert_stdout_eq_str("test");
}

Test(my_putstr, test2)
{
    close(STDOUT_FILENO);

    cr_assert_eq(my_putstr("Hello"), -1);
}

Test(my_putstr, test3, .init = cr_redirect_stdout)
{
    my_putstr(NULL);
    cr_assert_stdout_eq_str("(null)\0");
}

Test(my_putnbr_base, test1, .init = cr_redirect_stdout)
{
    my_putnbr_base(-10,"0123456789ABCDEF");
    cr_assert_stdout_eq_str("-A");
}

Test(my_putnbr_base, test2, .init = cr_redirect_stdout)
{
    my_putnbr_base(0,"ABCED");
    cr_assert_stdout_eq_str("0");
}

Test(my_putnbr_base, test3)
{
    cr_assert_eq(my_putnbr_base(-10,"\n"), 1);
}

Test(my_putnbr_base, test4)
{
    cr_assert_eq(my_putnbr_base(-10,""), 1);
}