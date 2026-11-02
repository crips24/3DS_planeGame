/*
** EPITECH PROJECT, 2026
** LIBMY
** File description:
** tests unitaires de my_printf
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "libmy.h"
#include <math.h>

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(my_printf, simple_string, .init = redirect_all_std)
{
    int ret = my_printf("hello world");

    cr_assert_stdout_eq_str("hello world");
    cr_assert_eq(ret, 11);
}

Test(my_printf, string_conv, .init = redirect_all_std)
{
    my_printf("Hello %s\n", "world !");
    cr_assert_stdout_eq_str("Hello world !\n");
}

Test(my_printf, null_string, .init = redirect_all_std)
{
    my_printf("%s", (char *)0);
    cr_assert_stdout_eq_str("(null)");
}

Test(my_printf, char_and_percent, .init = redirect_all_std)
{
    int ret = my_printf("%c%%%c", 'a', 'b');

    cr_assert_stdout_eq_str("a%b");
    cr_assert_eq(ret, 3);
}

Test(my_printf, ints, .init = redirect_all_std)
{
    int ret = my_printf("%d %i %d", 42, -7, (int)-2147483648);

    cr_assert_stdout_eq_str("42 -7 -2147483648");
    cr_assert_eq(ret, 17);
}

Test(my_printf, unsigned_bases, .init = redirect_all_std)
{
    int ret = my_printf("%u %o %x %X", 255, 255, 255, 255);

    cr_assert_stdout_eq_str("255 377 ff FF");
    cr_assert_eq(ret, 13);
}

Test(my_printf, unsigned_limits, .init = redirect_all_std)
{
    int ret = my_printf("%u %x %o", -1, 0, 0);

    cr_assert_stdout_eq_str("4294967295 0 0");
    cr_assert_eq(ret, 14);
}

Test(my_printf, length_modifiers, .init = redirect_all_std)
{
    int ret = my_printf("%hhd %hd %ld %lld", 200, 70000, 3000000000L,
        -9223372036854775807LL - 1);

    cr_assert_stdout_eq_str("-56 4464 3000000000 -9223372036854775808");
    cr_assert_eq(ret, 40);
}

Test(my_printf, pointer, .init = redirect_all_std)
{
    int ret = my_printf("%p %p", (void *)0, (void *)0x2a);

    cr_assert_stdout_eq_str("(nil) 0x2a");
    cr_assert_eq(ret, 10);
}

Test(my_printf, width_char1, .init = redirect_all_std)
{
    int ret = my_printf("%5c", 'c');

    cr_assert_stdout_eq_str("    c");
    cr_assert_eq(ret, 5);
}

Test(my_printf, width_char_ptr, .init = redirect_all_std)
{
    int ret = my_printf("%*s", 5, "test");

    cr_assert_stdout_eq_str(" test");
    cr_assert_eq(ret, 5);
}

Test(my_printf, width_str1, .init = redirect_all_std)
{
    int ret = my_printf("%5s", "test");

    cr_assert_stdout_eq_str(" test");
    cr_assert_eq(ret, 5);
}


Test(my_printf, width_str_ptr, .init = redirect_all_std)
{
    int ret = my_printf("%*c", 5, 'c');

    cr_assert_stdout_eq_str("    c");
    cr_assert_eq(ret, 5);
}


Test(my_printf, incomplete_str, .init = redirect_all_std)
{
    int ret = my_printf("%");

    cr_assert_stdout_eq_str("%");
    cr_assert_eq(ret, 1);
}


Test(float, test01, .init = redirect_all_std)
{
    my_printf("%f", 12.5);
    cr_assert_stdout_eq_str("12.500000");
}

Test(float, test02, .init = redirect_all_std)
{
    my_printf("%.2f", 12.5);
    cr_assert_stdout_eq_str("12.50");
}

Test(float, test03, .init = redirect_all_std)
{
    my_printf("%.0f", 12.0);
    cr_assert_stdout_eq_str("12");
}

Test(float, test04, .init = redirect_all_std)
{
    my_printf("%#.0f", 12.0);
    cr_assert_stdout_eq_str("12.");
}

Test(float, test05, .init = redirect_all_std)
{
    my_printf("%+010.2f", 12.5);
    cr_assert_stdout_eq_str("+000012.50");
}

Test(float, test06, .init = redirect_all_std)
{
    my_printf("%-10.2f", 12.5);
    cr_assert_stdout_eq_str("12.50     ");
}

Test(float, test07, .init = redirect_all_std)
{
    my_printf("% f", 12.5);
    cr_assert_stdout_eq_str(" 12.500000");
}

Test(float, test08, .init = redirect_all_std)
{
    my_printf("%F", __builtin_inff());
    cr_assert_stdout_eq_str("INF");
}

Test(float, test09, .init = redirect_all_std)
{
    my_printf("%lf", 12.5);
    cr_assert_stdout_eq_str("12.500000");
}

Test(float, test10, .init = redirect_all_std)
{
    my_printf("%Lf", 12.5L);
    cr_assert_stdout_eq_str("12.500000");
}

Test(float, test11, .init = redirect_all_std)
{
    my_printf("%.3f", 12.125);
    cr_assert_stdout_eq_str("12.125");
}

Test(float, test12, .init = redirect_all_std)
{
    my_printf("%.2f", 0.5);
    cr_assert_stdout_eq_str("0.50");
}

Test(float, test13, .init = redirect_all_std)
{
    my_printf("%.0f", 0.0);
    cr_assert_stdout_eq_str("0");
}

Test(float, test14, .init = redirect_all_std)
{
    my_printf("%#.0f", 0.0);
    cr_assert_stdout_eq_str("0.");
}

Test(float, test15, .init = redirect_all_std)
{
    my_printf("%#f", 12.5);
    cr_assert_stdout_eq_str("12.500000");
}

Test(float, test16, .init = redirect_all_std)
{
    my_printf("%10.2f", 12.5);
    cr_assert_stdout_eq_str("     12.50");
}

Test(float, test17, .init = redirect_all_std)
{
    my_printf("%010.2f", 12.5);
    cr_assert_stdout_eq_str("0000012.50");
}

Test(float, test18, .init = redirect_all_std)
{
    my_printf("%05.2f", 12.5);
    cr_assert_stdout_eq_str("12.50");
}

Test(float, test19, .init = redirect_all_std)
{
    my_printf("%-010.2f", 12.5);
    cr_assert_stdout_eq_str("12.50     ");
}

Test(float, test20, .init = redirect_all_std)
{
    my_printf("%-10.2f", 0.5);
    cr_assert_stdout_eq_str("0.50      ");
}

Test(float, test21, .init = redirect_all_std)
{
    my_printf("%010.2f", 0.5);
    cr_assert_stdout_eq_str("0000000.50");
}

Test(float, test22, .init = redirect_all_std)
{
    my_printf("%+f", 12.5);
    cr_assert_stdout_eq_str("+12.500000");
}

Test(float, test23, .init = redirect_all_std)
{
    my_printf("% f", 12.5);
    cr_assert_stdout_eq_str(" 12.500000");
}

Test(float, test24, .init = redirect_all_std)
{
    my_printf("%+ f", 12.5);
    cr_assert_stdout_eq_str("+12.500000");
}

Test(float, test25, .init = redirect_all_std)
{
    my_printf("%.2f", -12.5);
    cr_assert_stdout_eq_str("-12.50");
}

Test(float, test26, .init = redirect_all_std)
{
    my_printf("%+010.2f", -12.5);
    cr_assert_stdout_eq_str("-000012.50");
}

Test(float, test27, .init = redirect_all_std)
{
    my_printf("%-+10.2f", 12.5);
    cr_assert_stdout_eq_str("+12.50    ");
}

Test(float, test28, .init = redirect_all_std)
{
    my_printf("%f", -0.0);
    cr_assert_stdout_eq_str("-0.000000");
}

Test(float, test29, .init = redirect_all_std)
{
    my_printf("%f", INFINITY);
    cr_assert_stdout_eq_str("inf");
}

Test(float, test30, .init = redirect_all_std)
{
    my_printf("%F", NAN);
    cr_assert_stdout_eq_str("NAN");
}

Test(float, test31, .init = redirect_all_std)
{
    my_printf("%f", NAN);
    cr_assert_stdout_eq_str("nan");
}

Test(float, test32, .init = redirect_all_std)
{
    my_printf("%10f", INFINITY);
    cr_assert_stdout_eq_str("       inf");
}

Test(float, test33, .init = redirect_all_std)
{
    my_printf("%-10f", INFINITY);
    cr_assert_stdout_eq_str("inf       ");
}

Test(float, test34, .init = redirect_all_std)
{
    my_printf("%F", INFINITY);
    cr_assert_stdout_eq_str("INF");
}

Test(scientific, test01, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%e", 12.5), 12);
    cr_assert_stdout_eq_str("1.250000e+01");
}

Test(scientific, test02, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%.2e", 12.5), 8);
    cr_assert_stdout_eq_str("1.25e+01");
}

Test(scientific, test03, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%.0e", 12.0), 5);
    cr_assert_stdout_eq_str("1e+01");
}

Test(scientific, test04, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%#.0e", 12.0), 6);
    cr_assert_stdout_eq_str("1.e+01");
}

Test(scientific, test05, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%+010.2e", 12.5), 10);
    cr_assert_stdout_eq_str("+01.25e+01");
}

Test(scientific, test06, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%e", 0.125), 12);
    cr_assert_stdout_eq_str("1.250000e-01");
}

Test(scientific, test07, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%e", 12500.0), 12);
    cr_assert_stdout_eq_str("1.250000e+04");
}

Test(scientific, test08, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%E", 12.5), 12);
    cr_assert_stdout_eq_str("1.250000E+01");
}

Test(scientific, test09, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%+e", -12.5), 13);
    cr_assert_stdout_eq_str("-1.250000e+01");
}

Test(scientific, test10, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("% e", 12.5), 13);
    cr_assert_stdout_eq_str(" 1.250000e+01");
}

Test(scientific, test11, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%010.2e", 12.5), 10);
    cr_assert_stdout_eq_str("001.25e+01");
}

Test(scientific, test12, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%-15.2e", 12.5), 15);
    cr_assert_stdout_eq_str("1.25e+01       ");
}

Test(scientific, test13, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%e", 0.0), 12);
    cr_assert_stdout_eq_str("0.000000e+00");
}

Test(scientific, test14, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%e", 0.5), 12);
    cr_assert_stdout_eq_str("5.000000e-01");
}

Test(scientific, test15, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%e", 1000000.0), 12);
    cr_assert_stdout_eq_str("1.000000e+06");
}

Test(scientific, test16, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%.3e", 0.125), 9);
    cr_assert_stdout_eq_str("1.250e-01");
}

Test(general, test01, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%g", 12.5), 4);
    cr_assert_stdout_eq_str("12.5");
}

Test(general, test02, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%.4g", 12.5), 4);
    cr_assert_stdout_eq_str("12.5");
}

Test(general, test03, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%.3g", 125.0), 3);
    cr_assert_stdout_eq_str("125");
}

Test(general, test04, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%.3g", 12500.0), 8);
    cr_assert_stdout_eq_str("1.25e+04");
}

Test(general, test05, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%.4g", 0.000125), 8);
    cr_assert_stdout_eq_str("0.000125");
}

Test(general, test06, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%.3g", 0.0000125), 8);
    cr_assert_stdout_eq_str("1.25e-05");
}

Test(general, test07, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%#g", 12.5), 7);
    cr_assert_stdout_eq_str("12.5000");
}

Test(general, test08, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%#.4g", 12.5), 5);
    cr_assert_stdout_eq_str("12.50");
}

Test(general, test09, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%G", 12500.0), 5);
    cr_assert_stdout_eq_str("12500");
}

Test(general, test10, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%+g", 12.5), 5);
    cr_assert_stdout_eq_str("+12.5");
}

Test(general, test11, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("% g", 12.5), 5);
    cr_assert_stdout_eq_str(" 12.5");
}

Test(general, test12, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%010g", 12.5), 10);
    cr_assert_stdout_eq_str("00000012.5");
}

Test(general, test13, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%-10g", 12.5), 10);
    cr_assert_stdout_eq_str("12.5      ");
}

Test(general, test14, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%.0g", 12.5), 5);
    cr_assert_stdout_eq_str("1e+01");
}

Test(general, test15, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%g", 0.0), 1);
    cr_assert_stdout_eq_str("0");
}

Test(general, test16, .init = redirect_all_std)
{
    cr_assert_eq(my_printf("%#.0g", 12.0), 6);
    cr_assert_stdout_eq_str("1.e+01");
}

