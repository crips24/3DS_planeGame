/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** Tests for all strutils functions
*/

#include <criterion/criterion.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>
#include "../include/libmy.h"

Test(my_strcmp, test1)
{
    int expected = strcmp("pouet", "pouet");
    int actual = my_strcmp("pouet", "pouet");

    cr_assert_eq(actual, expected);
}

Test(my_strcmp, test2)
{
    int expected = my_strcmp("pouet", "pouet");
    int actual = strcmp("pouet", "pouet");

    cr_assert_eq(actual, expected);
}

Test(my_strcmp, test3)
{
    int expected = strcmp("pouet", "pouaet");
    int actual = my_strcmp("pouet", "pouaet");

    cr_assert_gt(actual, expected);
}

Test(my_strcmp, test4)
{
    int expected = strcmp("pouet", "boome");
    int actual = my_strcmp("pouet", "boome");

    cr_assert_gt(actual, expected);
}

Test(my_strcmp, test5)
{
    int expected = strcmp("pouet", "");
    int actual = my_strcmp("pouet", "");

    cr_assert_lt(actual, expected);
}

Test(my_strcmp, test6)
{
    int expected = strcmp("", "boome");
    int actual = my_strcmp("", "boome");

    cr_assert_gt(actual, expected);
}

Test(my_strcmp, test7)
{
    int expected = strcmp("", "");
    int actual = my_strcmp("", "");

    cr_assert_eq(actual, expected);
}

Test(my_strcmp, test8)
{
    int expected = strcmp("pouet", "boome");
    int actual = my_strcmp("pouet", "boome");

    cr_assert_gt(actual, expected);
}

Test(my_strncmp, test1)
{
    int expected = strncmp("pouet", "pouet", 0);
    int actual = my_strncmp("pouet", "pouet", 0);

    cr_assert_eq(actual, expected);
}

Test(my_strncmp, test2)
{
    int expected = my_strncmp("pouet", "pouet", 3);
    int actual = strncmp("pouet", "pouet", 3);

    cr_assert_eq(actual, expected);
}

Test(my_strncmp, test3)
{
    int expected = strncmp("pouet", "pouaet", 3);
    int actual = my_strncmp("pouet", "pouaet", 3);

    cr_assert_eq(actual, expected);
}

Test(my_strncmp, test4)
{
    int expected = strncmp("pouet", "boome", 3);
    int actual = my_strncmp("pouet", "boome", 3);

    cr_assert_gt(actual, expected);
}

Test(my_strncmp, test5)
{
    int expected = strncmp("pouet", "", 3);
    int actual = my_strncmp("pouet", "", 3);

    cr_assert_lt(actual, expected);
}

Test(my_strncmp, test6)
{
    int expected = strncmp("", "boome", 3);
    int actual = my_strncmp("", "boome", 3);

    cr_assert_gt(actual, expected);
}

Test(my_strncmp, test7)
{
    int expected = strncmp("", "", 3);
    int actual = my_strncmp("", "", 3);

    cr_assert_eq(actual, expected);
}

Test(my_strncmp, test8)
{
    int expected = strncmp("pouet", "boome", 0);
    int actual = my_strncmp("pouet", "boome", 0);

    cr_assert_eq(actual, expected);
}

Test(my_strncpy, test1)
{
    char dest[6] = {0};

    my_strncpy(dest, "HelloWorld", 5);
    cr_assert_str_eq(dest, "Hello");
}

Test(my_strncpy, test2)
{
    char dest[20] = {0};

    my_strncpy(dest, "HelloWorld", 11);
    cr_assert_str_eq(dest, "HelloWorld");
}

Test(my_strcpy, test1)
{
    char dest[11] = {0};
    my_strcpy(dest, "HelloWorld");
    cr_assert_str_eq(dest, "HelloWorld");
}

Test(my_revstr, test1)
{
    cr_assert_str_eq(my_revstr(strdup("HelloWorld")), strdup("dlroWolleH"));
}

Test(my_strncat, test1)
{
    char destactual[20] = "hello";
    char destexpected[20] = "hello";
    char *expected = strncat(destexpected, "world", 2);
    char *actual = my_strncat(destactual, "world", 2);

    cr_assert_str_eq(actual, expected);
}

Test(my_strncat, test2)
{
    char destactual[20] = "";
    char destexpected[20] = "";
    char *expected = strncat(destexpected, "world", 2);
    char *actual = my_strncat(destactual, "world", 2);

    cr_assert_str_eq(actual, expected);
}

Test(my_strncat, test3)
{
    char destactual[20] = "hello";
    char destexpected[20] = "hello";
    char *expected = strncat(destexpected, "", 2);
    char *actual = my_strncat(destactual, "", 2);

    cr_assert_str_eq(actual, expected);
}

Test(my_strncat, test4)
{
    char destactual[20] = "";
    char destexpected[20] = "";
    char *expected = strncat(destexpected, "", 2);
    char *actual = my_strncat(destactual, "", 2);

    cr_assert_str_eq(actual, expected);
}

Test(my_strncat, test6)
{
    char destactual[20] = "hello";
    char destexpected[20] = "hello";
    char *expected = strncat(destexpected, "world", 20);
    char *actual = my_strncat(destactual, "world", 20);

    cr_assert_str_eq(actual, expected);
}

Test(my_strncat, test7)
{
    char destactual[20] = "hello";
    char destexpected[20] = "hello";
    char *expected = strncat(destexpected, "world", 0);
    char *actual = my_strncat(destactual, "world", 0);

    cr_assert_str_eq(actual, expected);
}

Test(my_strncat, test8)
{
    char destactual[20] = "hello";
    char destexpected[20] = "hello";
    char *expected = strncat(destexpected, NULL, 0);
    char *actual = my_strncat(destactual, NULL, 0);

    cr_assert_str_eq(actual, expected);
}

Test(my_strncat, test9)
{
    char destactual[20] = "hello";
    char destexpected[20] = "hello";
    char *expected = strncat(NULL, "world", 0);
    char *actual = my_strncat(NULL, "world", 0);

    cr_assert_eq(actual, expected);
}

Test(my_strcat, test1)
{
    char destactual[20] = "hello";
    char destexpected[20] = "hello";
    char *expected = strcat(destexpected, "world");
    char *actual = my_strcat(destactual, "world");

    cr_assert_str_eq(actual, expected);
}

Test(my_strcat, test2)
{
    char destactual[20] = "hello";
    char destexpected[20] = "hello";
    char *expected = strcat(destexpected, "");
    char *actual = my_strcat(destactual, "");

    cr_assert_str_eq(actual, expected);
}

Test(my_strcat, test3)
{
    char destactual[20] = "";
    char destexpected[20] = "";
    char *expected = strcat(destexpected, "world");
    char *actual = my_strcat(destactual, "world");

    cr_assert_str_eq(actual, expected);
}

Test(my_strcat, test4)
{
    char destactual[20] = "";
    char destexpected[20] = "";
    char *expected = strcat(destexpected, "");
    char *actual = my_strcat(destactual, "");

    cr_assert_str_eq(actual, expected);
}

Test(my_strcat, test5)
{
    char destactual[20] = "";
    char destexpected[20] = "";
    char *actual = my_strcat(NULL, "");

    cr_assert_eq(actual, NULL);
}

Test(my_strupcase, test1)
{
    cr_assert_str_eq(my_strupcase(strdup("test")), "TEST");
}

Test(my_strupcase, test2)
{
    cr_assert_str_eq(my_strupcase(strdup("tEst")), "TEST");
}

Test(my_strupcase, test3)
{
    cr_assert_str_eq(my_strupcase(strdup("TEST")), "TEST");
}

Test(my_strupcase, test4)
{
    cr_assert_str_eq(my_strupcase(strdup("")), "");
}

Test(my_strupcase, test5)
{
    cr_assert_str_eq(my_strupcase(strdup("{tEst}")), "{TEST}");
}

Test(my_strlowcase, test1)
{
    cr_assert_str_eq(my_strlowcase(strdup("test")), "test");
}

Test(my_strlowcase, test2)
{
    cr_assert_str_eq(my_strlowcase(strdup("tEst")), "test");
}

Test(my_strlowcase, test3)
{
    cr_assert_str_eq(my_strlowcase(strdup("TEST")), "test");
}

Test(my_strlowcase, test4)
{
    cr_assert_str_eq(my_strlowcase(strdup("")), "");
}

Test(my_strlowcase, test5)
{
    cr_assert_str_eq(my_strlowcase(strdup("{TEST1}")), "{test1}");
}

Test(my_strstr, test1)
{
    cr_assert_str_eq(my_strstr("super", "up"), strstr("super", "up"));
}

Test(my_strstr, test2)
{
    cr_assert_eq(my_strstr("super", "prout"), strstr("super", "prout"));
}

Test(my_strstr, test3)
{
    cr_assert_eq(my_strstr("super", "superpouet"), strstr("super", "superpouet"));
}

Test(my_strstr, test4)
{
    cr_assert_str_eq(my_strstr("", ""), strstr("", ""));
}

Test(my_strstr, test5)
{
    cr_assert_eq(my_strstr("", "blab"), strstr("", "bla"));
}

Test(my_strstr, test6)
{
    cr_assert_str_eq(my_strstr("bla", ""), strstr("bla", ""));
}

Test(my_strcapitalize, test1)
{
    char * expected = "{Hey, How Are You? 42words Forty-Two; Fifty+One}";
    char * actual = my_strcapitalize(strdup("{hey, how are you? 42WORds forty-two; fifty+one}"));

    cr_assert_str_eq(actual, expected);
}

Test(my_strcapitalize, test2)
{
    char * expected = "";
    char * actual = my_strcapitalize(strdup(""));

    cr_assert_str_eq(actual, expected);
}

Test(my_str_to_word_array, test1)
{
    char **result = my_str_to_word_array("test aha 123 {-}");
    char *expected[] = {"test", "aha", "123", NULL};

    cr_assert_str_eq(result[0], expected[0]);
    cr_assert_str_eq(result[1], expected[1]);
    cr_assert_str_eq(result[2], expected[2]);
    cr_assert_null(result[3]);
}
