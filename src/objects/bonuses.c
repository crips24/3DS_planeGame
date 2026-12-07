/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** functions for the clickable bonuses
*/

#include <complex.h>
#include <stdarg.h>
#include <fcntl.h>
#include "hunter.h"
#include <stdlib.h>

void bonus_free(struct citro_info *prog, gameobject_t *self)
{
    (void)prog;
    // sfSprite_destroy(self->sprite.sprite);
    free(self->object);
    free(self);
}

void destroy_bonus(struct game_info *game, gameobject_t *obj)
{
    int i = 0;

    while (game->objects[i] != obj)
        i++;
    // sfSprite_destroy(obj->sprite.sprite);
    free(obj->object);
    free(obj);
    for (; i < game->nb_objects - 1; i++)
        game->objects[i] = game->objects[i + 1];
    game->nb_objects--;
}

void bonus_logic(struct citro_info *prog, struct game_info *game)
{
    // sfVector2i test = sfMouse_getPositionRenderWindow(prog->window);
    // sfVector2f mice = sfRenderWindow_mapPixelToCoords(prog->window,
    //     test, prog->camera);
    // gameobject_t *self = game->current;

    // if (mice.x >= self->pos_x - self->sprite.scale_x / 2 &&
    //     mice.y >= self->pos_y - self->sprite.scale_y / 2 &&
    //     mice.x <= self->pos_x + self->sprite.scale_x / 2 &&
    //     mice.y <= self->pos_y + self->sprite.scale_y / 2 &&
    //     sfMouse_isButtonPressed(sfMouseLeft)){
    //     (((struct player_s *)game->objects[0]->object))->health++;
    //     destroy_bonus(game, self);
    // }
}

void spawn_bonus(struct game_info *game)
{
    gameobject_t *bonus = NULL;

    for (int i = 0; i < 4; i++) {
        bonus = create_object(game, 6);
        if (!bonus)
            return;
        bonus->pos_x = (float)(rand() % game->map_width);
        bonus->pos_y = (float)(rand() % game->map_height);
    }
}

void bonus_render(struct citro_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    C2D_Sprite *sprite = &self->sprite.sprite;

    C2D_SpriteSetPos(sprite, self->pos_x - game->cam_x, self->pos_y - game->cam_y);
    C2D_DrawSprite(sprite);
}
