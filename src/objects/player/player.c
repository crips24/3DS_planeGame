/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** functions for the player
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Clock.h>
#include <SFML/System/Time.h>
#include <SFML/System/Types.h>
#include <SFML/Window/Keyboard.h>
#include <stdarg.h>
#include <stdlib.h>
#include <fcntl.h>
#include "libmy/listutils.h"
#include "hunter.h"
#include <stdio.h>
#include "libmy/printf.h"

void player_render(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->objects[0];
    sfSprite *sprite = self->sprite.sprite;

    sfSprite_setPosition(sprite, (sfVector2f){self->pos_x, self->pos_y});
    sfRenderWindow_drawSprite(prog->window, sprite, NULL);
}

void player_logic(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->objects[0];

    (void)prog;
    if (sfKeyboard_isKeyPressed(sfKeyZ))
        self->pos_y--;
    if (sfKeyboard_isKeyPressed(sfKeyQ))
        self->pos_x--;
    if (sfKeyboard_isKeyPressed(sfKeyS))
        self->pos_y++;
    if (sfKeyboard_isKeyPressed(sfKeyD))
        self->pos_x++;
}
