/*
** EPITECH PROJECT, 2026
** hunter
** File description:
** dummy functions for unimplemented stuff
*/

#include "hunter.h"

void dummy_render(struct citro_info *prog, struct game_info *game)
{
    (void)prog;
    (void)game;
    debug_print(prog, "something proablby went wrong or"
        " i'm just a really cool placeholder\n");
}

void dummy_logic(struct citro_info *prog, struct game_info *game)
{
    (void)prog;
    (void)game;
    // debug_print(prog, "hmmm, this logic isn't defined yet\n");
}

void dummy_free(struct citro_info *prog, gameobject_t *self)
{
    (void)self;
    debug_print(prog, "hippity hoppity nothing of use was freed\n");
}
