/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** bullets
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Window/Keyboard.h>
#include <SFML/Window/Mouse.h>
#include <math.h>
#include <stdlib.h>
#include "hunter.h"

static void remove_object(struct game_info *game, gameobject_t *obj)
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

static void spawn_bullet(struct game_info *game, gameobject_t *player)
{
    gameobject_t *obj = create_object(game, 3);
    struct player *plane = player->object;
    struct bullet *b;

    if (!obj)
        return;
    b = obj->object;
    obj->pos_x = player->pos_x;
    obj->pos_y = player->pos_y;
    b->ttl = BULLET_TTL;
    b->angle = plane->angle;
    b->speed = BULLET_SPEED;
    b->vel_x = cosf(b->angle) * b->speed + plane->vel_x;
    b->vel_y = sinf(b->angle) * b->speed + plane->vel_y;
}

void bullet_fire(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *player = game->objects[0];
    int trigger = sfMouse_isButtonPressed(sfMouseLeft)
        || sfKeyboard_isKeyPressed(sfKeySpace);

    (void)prog;
    if (trigger)
        spawn_bullet(game, player);
}

void bullet_logic(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    struct bullet *b = self->object;
    const float dt = 1.0f / 60.0f;

    (void)prog;
    self->pos_x += b->vel_x * dt;
    self->pos_y += b->vel_y * dt;
    b->ttl--;
    if (b->ttl <= 0)
        remove_object(game, self);
}

void bullet_render(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    struct bullet *b = self->object;
    sfSprite *sprite = self->sprite.sprite;

    sfSprite_setPosition(sprite, (sfVector2f){self->pos_x, self->pos_y});
    sfSprite_setRotation(sprite, b->angle * 180.f / PI);
    sfRenderWindow_drawSprite(prog->window, sprite, NULL);
}
