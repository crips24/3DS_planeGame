/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** returns the first encountered number in a string
*/

#include "libmy.h"

static int pwis(int x, int n)
{
    int res = x;

    for (int i = 1; i < n; i++){
        res *= x;
    }
    if (n == 0){
        return 1;
    }
    return res;
}

static int post_proc(char const *str, int start_idx, int len, int mult)
{
    long actual_result = 0;

    if (start_idx == - 42){
        return 0;
    }
    if (len > 11){
        return 0;
    }
    for (int i = 0; i < len; i++){
        actual_result += (str[i + start_idx] - 48) *
            pwis(10, len - i - 1) * mult;
        if (actual_result > 2147483647 || actual_result < -2147483648){
            return 0;
        }
    }
    return actual_result;
}

static int process(char const *str, int i)
{
    int mult = 1;
    int start_idx = -42;
    int end_idx = -42;

    while (i < my_strlen(str)){
        if (str[i] >= '0' && str[i] <= '9')
            end_idx = i;
        if (start_idx != -42 && end_idx != i)
            break;
        if (str[i] == '-')
            mult *= -1;
        if (str[i] == '+')
            mult *= 1;
        if (end_idx != -42 && start_idx == -42)
            start_idx = end_idx;
        i++;
    }
    return post_proc(str, start_idx, end_idx - start_idx + 1, mult);
}

int my_getnbr(char const *str)
{
    if (!(str[0] == '-' || str[0] == '+' || (str[0] >= '0' && str[0] <= '9'))){
        return 0;
    } else {
        return process(str, 0);
    }
}
