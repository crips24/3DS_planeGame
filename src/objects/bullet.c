/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** bullets
*/

#include <math.h>
#include <stdlib.h>
#include "c2d/sprite.h"
#include "hunter.h"

void bullet_free(struct citro_info *prog, gameobject_t *self)
{
    (void)prog;
    // sfSprite_destroy(self->sprite.sprite);
    free(self->object);
    free(self);
}

static void destroy_bullet(struct game_info *game, gameobject_t *obj)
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

static void spawn_bullet(struct game_info *game, gameobject_t *player)
{
    gameobject_t *obj = create_object(game, 3);
    struct player_s *plane = player->object;
    struct bullet *bullet;

    if (!obj)
        return;
    bullet = obj->object;
    obj->pos_x = player->pos_x;
    obj->pos_y = player->pos_y;
    bullet->ttl = BULLET_TTL;
    bullet->angle = plane->angle;
    bullet->speed = BULLET_SPEED;
    bullet->vel_x = cosf(bullet->angle) * bullet->speed + plane->vel_x;
    bullet->vel_y = sinf(bullet->angle) * bullet->speed + plane->vel_y;
    bullet->hostile = 0;
}

void bullet_fire(struct citro_info *prog, struct game_info *game)
{
    gameobject_t *player = game->objects[0];

    (void)prog;
    if ((prog->kDown & KEY_A || prog->kHeld & KEY_A))
        spawn_bullet(game, player);
}

static void check_enemy(gameobject_t *self, struct game_info *game)
{
    struct bullet *bullet = self->object;
    gameobject_t *target;
    int i;

    for (i = 0; i < game->nb_objects; i++) {
        target = game->objects[i];
        if (target->type != 2)
            continue;
        
        if (!rect_intersect_check(get_rekt(self->sprite.sprite), get_rekt(target->sprite.sprite)))
            continue;
        ((struct enemy *)target->object)->health--;
        bullet->ttl = 0;
        break;
    }
}

static void check_collision(gameobject_t *self, struct game_info *game)
{
    struct bullet *bullet = self->object;
    gameobject_t *player_obj = game->objects[0];
    struct player_s *player = player_obj->object;

    if (bullet->hostile == 1) {
        if (!rect_intersect_check(get_rekt(self->sprite.sprite), get_rekt(player_obj->sprite.sprite)))
            return;
        player->health--;
        bullet->ttl = 0;
        game->shake_step = 1;
        return;
    }
    check_enemy(self, game);
}

void bullet_logic(struct citro_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    struct bullet *bullet = self->object;
    const float dt = 1.0f / 60.0f;

    (void)prog;
    self->pos_x += bullet->vel_x * dt;
    self->pos_y += bullet->vel_y * dt;
    bullet->ttl--;
    if (bullet->ttl <= 0)
        return destroy_bullet(game, self);
    check_collision(self, game);
}

void bullet_render(struct citro_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    C2D_Sprite *sprite = &self->sprite.sprite;

    C2D_SpriteSetPos(sprite, self->pos_x - game->cam_x, self->pos_y - game->cam_y);
    C2D_SpriteSetRotationDegrees(sprite, self->sprite.rotation);
    C2D_DrawSprite(sprite);
}
