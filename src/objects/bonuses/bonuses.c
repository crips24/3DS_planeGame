/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** functions for the clouds
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Clock.h>
#include <SFML/System/Time.h>
#include <SFML/System/Types.h>
#include <SFML/System/Vector2.h>
#include <SFML/Window/Keyboard.h>
#include <SFML/Window/Mouse.h>
#include <complex.h>
#include <stdarg.h>
#include <fcntl.h>
#include "hunter.h"
#include "libmy/printf.h"
#include <stdlib.h>

void bonus_free(struct sfml_info *prog, gameobject_t *self)
{
    (void)prog;
    sfSprite_destroy(self->sprite.sprite);
    free(self->object);
    free(self);
}

void bonus_logic(struct sfml_info *prog, struct game_info *game)
{
    sfVector2i test = sfMouse_getPositionRenderWindow(prog->window);
    sfVector2f mice = sfRenderWindow_mapPixelToCoords(prog->window,
        test, prog->camera);
    gameobject_t *self = game->current;

    if (mice.x >= self->pos_x - self->sprite.scale_x / 2 &&
        mice.y >= self->pos_y - self->sprite.scale_y / 2 &&
        mice.x <= self->pos_x + self->sprite.scale_x / 2 &&
        mice.y <= self->pos_y + self->sprite.scale_y / 2 &&
        sfMouse_isButtonPressed(sfMouseLeft)){
        (((struct player_s *)game->objects[0]->object))->health++;
        bonus_free(prog, self);
    }
}

void spawn_bonus(struct game_info *game)
{
    gameobject_t *bonus = NULL;

    for (int i = 0; i < 6; i++) {
        bonus = create_object(game, game->wave);
        if (!bonus)
            return;
        bonus->pos_x = (float)(rand() % game->map_width);
        bonus->pos_y = (float)(rand() % game->map_height);
    }
}

void bonus_render(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    sfSprite *sprite = self->sprite.sprite;

    sfSprite_setPosition(sprite, (sfVector2f){self->pos_x, self->pos_y});
    sfRenderWindow_drawSprite(prog->window, sprite, NULL);
}
