/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** functions for the clouds
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Clock.h>
#include <SFML/System/Time.h>
#include <SFML/System/Types.h>
#include <SFML/System/Vector2.h>
#include <SFML/Window/Keyboard.h>
#include <stdarg.h>
#include <fcntl.h>
#include "hunter.h"
#include "libmy/printf.h"
#include <stdlib.h>

void smoke_free(struct sfml_info *prog, gameobject_t *self)
{
    (void)prog;
    sfSprite_destroy(self->sprite.sprite);
    free(self->object);
    free(self);
}

static void destroy_smoke(struct game_info *game, gameobject_t *obj)
{
    int i = 0;

    while (game->objects[i] != obj)
        i++;
    sfSprite_destroy(obj->sprite.sprite);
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
    sfSprite_setScale(self->sprite.sprite, (sfVector2f){0.5, 0.5});
}

void smoke_logic(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;

    (void)prog;
    ((struct smoke *)(self->object))->ttl--;
    if (((struct smoke *)(self->object))->ttl < 35)
        self->sprite.curr_anim_frame = 1;
    if (((struct smoke *)(self->object))->ttl == 0)
        destroy_smoke(game, self);
}

void smoke_render(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    sfSprite *sprite = self->sprite.sprite;

    sfSprite_setTextureRect(sprite,
        (sfIntRect){self->sprite.curr_anim_frame * self->sprite.scale_x, 0,
            self->sprite.scale_x, self->sprite.scale_y});
    sfSprite_setPosition(sprite, (sfVector2f){self->pos_x, self->pos_y});
    sfRenderWindow_drawSprite(prog->window, sprite, NULL);
}
