/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** Tests for all of the checkutils functions
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include "../include/libmy.h"
#include "libmy/checkutils.h"



Test(my_is_prime, test1)
{
    cr_assert_eq(my_is_prime(2), 1);
}

Test(my_is_prime, test2)
{
    cr_assert_eq(my_is_prime(2147483647), 1);
}

Test(my_is_prime, test3)
{
    cr_assert_eq(my_is_prime(4), 0);
}

Test(my_is_prime, test4)
{
    cr_assert_eq(my_is_prime(5), 1);
}

Test(my_is_prime, test5)
{
    cr_assert_eq(my_is_prime(9), 0);
}

Test(my_is_prime, test6)
{
    cr_assert_eq(my_is_prime(-42), 0);
}

Test(my_isalpha, test1)
{
    cr_assert_eq(my_isalpha('a'), 1);
}

Test(my_isalpha, test2)
{
    cr_assert_eq(my_isalpha('A'), 1);
}

Test(my_isalpha, test3)
{
    cr_assert_eq(my_isalpha('1'), 0);
}

Test(my_isalpha, test4)
{
    cr_assert_eq(my_isalpha('{'), 0);
}

Test(my_isalpha, test5)
{
    cr_assert_eq(my_isalpha(']'), 0);
}

Test(my_islower, test1)
{
    cr_assert_eq(my_islower('1'), 0);
}

Test(my_islower, test2)
{
    cr_assert_eq(my_islower('g'), 1);
}

Test(my_islower, test3)
{
    cr_assert_eq(my_islower('}'), 0);
}

Test(my_isprintable, test1)
{
    cr_assert_eq(my_isprintable('1'), 1);
}

Test(my_isprintable, test2)
{
    cr_assert_eq(my_isprintable('\n'), 0);
}

Test(my_isprintable, test3)
{
    cr_assert_eq(my_isprintable(127), 0);
}

Test(my_isupper, test1)
{
    cr_assert_eq(my_isupper('1'), 0);
}

Test(my_isupper, test2)
{
    cr_assert_eq(my_isupper('G'), 1);
}

Test(my_isupper, test3)
{
    cr_assert_eq(my_isupper('}'), 0);
}

Test(my_str_isalpha, test1)
{
    cr_assert_eq(my_str_isalpha("a"), 1);
}

Test(my_str_isalpha, test2)
{
    cr_assert_eq(my_str_isalpha("A"), 1);
}

Test(my_str_isalpha, test3)
{
    cr_assert_eq(my_str_isalpha("1"), 0);
}

Test(my_str_isalpha, test4)
{
    cr_assert_eq(my_str_isalpha("{"), 0);
}

Test(my_str_isalpha, test5)
{
    cr_assert_eq(my_str_isalpha("{"), 0);
}

Test(my_str_islower, test1)
{
    cr_assert_eq(my_str_islower("a"), 1);
}

Test(my_str_islower, test2)
{
    cr_assert_eq(my_str_islower("A"), 0);
}

Test(my_str_islower, test3)
{
    cr_assert_eq(my_str_islower("1"), 0);
}

Test(my_str_islower, test4)
{
    cr_assert_eq(my_str_islower("{"), 0);
}

Test(my_str_isnum, test1)
{
    cr_assert_eq(my_str_isnum(" "), 0);
}

Test(my_str_isnum, test2)
{
    cr_assert_eq(my_str_isnum("A"), 0);
}

Test(my_str_isnum, test3)
{
    cr_assert_eq(my_str_isnum("1"), 1);
}

Test(my_str_isnum, test4)
{
    cr_assert_eq(my_str_isnum("{"), 0);
}

Test(my_str_isupper, test1)
{
    cr_assert_eq(my_str_isupper("a"), 0);
}

Test(my_str_isupper, test2)
{
    cr_assert_eq(my_str_isupper("A"), 1);
}

Test(my_str_isupper, test3)
{
    cr_assert_eq(my_str_isupper("1"), 0);
}

Test(my_str_isupper, test4)
{
    cr_assert_eq(my_str_isupper("{"), 0);
}

Test(my_str_isprintable, test1)
{
    cr_assert_eq(my_str_isprintable("1"), 1);
}

Test(my_str_isprintable, test2)
{
    cr_assert_eq(my_str_isprintable("\n"), 0);
}

Test(my_str_isprintable, test3)
{
        char test[6] = "test ";

    test[4]=127;
    cr_assert_eq(my_str_isprintable(test), 0);
}