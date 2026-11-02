/*
** EPITECH PROJECT, 2026
** LIBMY
** File description:
** ALL HEADER FILES FOR LINKED LISTS
*/

#ifndef LISTUTILS_H
    #define LISTUTILS_H
typedef struct linked_list {
    void *data;
    struct linked_list *next;
} linked_list_t;
int push_list(linked_list_t **list, void *data);
linked_list_t *my_params_to_list(int ac, char *const *av);
int my_list_size(linked_list_t const *begin);
void my_rev_list(linked_list_t **begin);
void my_sort_list(linked_list_t **begin, int (*cmp)(void *, void *));
void my_concat_list(linked_list_t **begin1, linked_list_t *begin2);
int free_list(linked_list_t **begin);
void my_merge(linked_list_t **begin1, linked_list_t *begin2,
    int (*cmp)(void *, void *));
linked_list_t *my_find_node(linked_list_t const *begin, void const *data_ref,
    int (*cmp)(void *, void const *));
int my_delete_nodes(linked_list_t **begin, void const *data_ref,
    int (*cmp)(void *, void const *));
int my_apply_on_nodes(linked_list_t *begin, int (*f)(void *));
int my_apply_on_matching_nodes(linked_list_t *begin, int (*f)(void *),
    void const *data_ref, int(*cmp)(void *, void const *));
void my_add_in_sorted_list(linked_list_t **begin, void *data,
    int (*cmp)(void *, void *));
int append_list(linked_list_t **list, void *data);
#endif
