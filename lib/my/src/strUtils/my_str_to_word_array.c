/*
** EPITECH PROJECT, 2026
** LIBMY.A
** File description:
** turns a string into an array of words
*/

#include "libmy/strutils.h"
#include <stdio.h>
#include <stdlib.h>

static int is_alphanum(char c)
{
    if ((c >= 'A' && c <= 'Z') ||
        (c >= 'a' && c <= 'z') ||
        (c >= '0' && c <= '9'))
        return 0;
    return 1;
}

static int count_words(char const *str, int len_str)
{
    int wording = 0;
    int n_words = 0;

    for (int i = 0; i <= len_str; i++){
        if (is_alphanum(str[i]) == 0 && wording == 0){
            n_words++;
            wording++;
        }
        if (is_alphanum(str[i]) == 1 && wording == 1)
            wording = 0;
    }
    return n_words;
}

static void check(const char *str, int i, int *wording, int *word_start_idx)
{
    if (is_alphanum(str[i]) == 0 && *wording == 0){
        *wording += 1;
        *word_start_idx = i;
    }
}

char **my_str_to_word_array(char const *str)
{
    int n_words = count_words(str, my_strlen(str));
    int wording = 0;
    int arr_index = 0;
    int word_start_idx = 0;
    char **arr = malloc((n_words + 1) * sizeof(char *));

    for (int i = 0; i <= my_strlen(str); i++){
        check(str, i, &wording, &word_start_idx);
        if (is_alphanum(str[i]) == 1 && wording == 1){
            wording = 0;
            arr[arr_index] = malloc((i - word_start_idx + 1) * sizeof(char));
            my_strncpy(arr[arr_index], &str[word_start_idx],
                i - word_start_idx);
            arr[arr_index][i - word_start_idx] = '\0';
            arr_index++;
        }
    }
    arr[arr_index] = NULL;
    return arr;
}
