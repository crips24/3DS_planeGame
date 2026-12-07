/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** functions for the clouds
*/

#include <stdarg.h>
#include <fcntl.h>
#include "c2d/sprite.h"
#include "hunter.h"
#include <stdlib.h>

void smoke_free(struct citro_info *prog, gameobject_t *self)
{
    (void)prog;
    // sfSprite_destroy(self->sprite.sprite);
    free(self->object);
    free(self);
}

static void destroy_smoke(struct game_info *game, gameobject_t *obj)
{
    int i = 0;

    while (game->objects[i] != obj)
        i++;
    // sfSprite_destroy(obj->sprite.sprite);
    free(obj->object);
    free(obj);
    for (; game->objects[i]; i++)
        game->objects[i] = game->objects[i + 1];
    game->nb_objects--;
}

void spawn_smoke(struct game_info *game)
{
    gameobject_t *self = create_object(game, 4);
    struct smoke *smok = self->object;
    gameobject_t *target_object = game->current;

    self->pos_x = target_object->pos_x;
    self->pos_y = target_object->pos_y;
    smok->ttl = 60;
    C2D_SpriteScale(&self->sprite.sprite, 0.5, 0.5);
}

void smoke_logic(struct citro_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;

    (void)prog;
    ((struct smoke *)(self->object))->ttl--;
    if (((struct smoke *)(self->object))->ttl < 35)
        self->sprite.curr_anim_frame = 1;
    if (((struct smoke *)(self->object))->ttl == 0)
        destroy_smoke(game, self);
}

void smoke_render(struct citro_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    C2D_Sprite *sprite = &self->sprite.sprite;

    C2D_SpriteFromSheet(sprite, self->sprite.sheet, self->sprite.curr_anim_frame);
    C2D_SpriteSetCenter(sprite, 0.5f, 0.5f);
    C2D_SpriteSetPos(sprite, self->pos_x - game->cam_x, self->pos_y - game->cam_y);
    C2D_SpriteScale(sprite, 0.5, 0.5);
    C2D_DrawSprite(sprite);
}
