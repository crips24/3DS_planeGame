/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** Tests for all of the computeutils functions
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include "../include/libmy.h"
#include "libmy/computeutils.h"



Test(my_compute_power_rec, test1)
{
    cr_assert_eq(my_compute_power_rec(2, 2), 4);
}

Test(my_compute_power_rec, test2)
{
    cr_assert_eq(my_compute_power_rec(2, -2), 0);
}

Test(my_compute_power_rec, test3)
{
    cr_assert_eq(my_compute_power_rec(2,1), 2);
}

Test(my_compute_power_rec, test4)
{
    cr_assert_eq(my_compute_power_rec(2,0), 1);
}

Test(my_compute_power_rec, test5)
{
    cr_assert_eq(my_compute_power_rec(2,123456), 0);
}

Test(my_compute_square_root, test1)
{
    cr_assert_eq(my_compute_square_root(-2), 0);
}

Test(my_compute_square_root, test2)
{
    cr_assert_eq(my_compute_square_root(4), 2);
}

Test(my_getnbr, test1)
{
    cr_assert_eq(my_getnbr("123gyu"), 123);
}

Test(my_getnbr, test2)
{
    cr_assert_eq(my_getnbr("-123abc"), -123);
}

Test(my_getnbr, test3)
{
    cr_assert_eq(my_getnbr("abcd-"), 0);
}

Test(my_getnbr, test4)
{
    cr_assert_eq(my_getnbr("-++-+42abcd"), 42);
}

Test(my_getnbr, test5)
{
    cr_assert_eq(my_getnbr("-++-+4209876586767abcd"), 0);
}

Test(my_getnbr, test6)
{
    cr_assert_eq(my_getnbr(""), 0);
}

Test(my_getnbr, test7)
{
    cr_assert_eq(my_getnbr("2147483648"), 0);
}

Test(my_getnbr, test8)
{
    cr_assert_eq(my_getnbr("-2147483649"), 0);
}

Test(my_getnbr, test9)
{
    cr_assert_eq(my_getnbr("+"), 0);
}

Test(my_getnbr, test10)
{
    cr_assert_eq(my_getnbr("+1"), 1);
}

Test(my_getnbr_base, test1)
{
    cr_assert_eq(my_getnbr_base("123","0123456789"), 123);
}
Test(my_getnbr_base, test2)
{
    cr_assert_eq(my_getnbr_base("-123","0123456789"), -123);
}

Test(my_getnbr_base, test3)
{
    cr_assert_eq(my_getnbr_base("123",""), 0);
}

Test(my_getnbr_base, test4)
{
    cr_assert_eq(my_getnbr_base("123","456"), 1);
}

Test(my_getnbr_base, test5)
{
    cr_assert_eq(my_getnbr_base("123","45\n6"), 0);
}