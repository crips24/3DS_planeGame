/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** bullets
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Clock.h>
#include <SFML/System/Time.h>
#include <SFML/System/Types.h>
#include <SFML/Window/Keyboard.h>
#include <math.h>
#include <stdarg.h>
#include <fcntl.h>
#include "hunter.h"
#include <stdlib.h>
#include "libmy/printf.h"

static void destroy_missile(struct game_info *game, gameobject_t *obj)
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

void missile_free(struct sfml_info *prog, gameobject_t *self)
{
    (void)prog;
    sfSprite_destroy(self->sprite.sprite);
    free(self->object);
    free(self);
}

static float wrap_angle(float a)
{
    while (a > PI)
        a -= 2.f * PI;
    while (a < -PI)
        a += 2.f * PI;
    return a;
}

static void missile_setup(struct game_info *game, struct missile_s *missile)
{
    gameobject_t *player_object = game->objects[0];
    struct player_s *player = player_object->object;

    missile->target_ptr = player->target_ptr;
    missile->target = missile->target_ptr == NULL ? NULL : *missile->target_ptr;
    missile->rot_rate = 15.0f;
    missile->max_speed = 225.f;
    missile->acceleration = 1720.f;
    missile->angle = 0.f;
    missile->angle = player->angle;
    missile->vel_x = cosf(missile->angle) * 100;
    missile->vel_y = sinf(missile->angle) * 100;
    missile->ttl = 600;
}

void missile_spawn(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *obj = create_object(game, 5);
    struct missile_s *missile;
    gameobject_t *player_object = game->objects[0];

    (void)prog;
    if (!obj)
        return;
    missile = obj->object;
    obj->pos_x = player_object->pos_x;
    obj->pos_y = player_object->pos_y;
    missile_setup(game, missile);
}

static void missile_move(gameobject_t *self,
    struct missile_s *missile, float angle_diff)
{
    float to_turn = 0.f;
    float speed = 0.f;

    if (fabsf(angle_diff) > MIN_ANGLE) {
        to_turn = fminf(missile->rot_rate * DT, fabsf(angle_diff));
        missile->angle += (angle_diff > 0.f) ? to_turn : -to_turn;
        missile->angle = wrap_angle(missile->angle);
    }
    missile->vel_x += cosf(missile->angle) * missile->acceleration * DT;
    missile->vel_y += sinf(missile->angle) * missile->acceleration * DT;
    speed = sqrtf(missile->vel_x *
        missile->vel_x + missile->vel_y * missile->vel_y);
    if (speed > missile->max_speed) {
        missile->vel_x *= missile->max_speed / speed;
        missile->vel_y *= missile->max_speed / speed;
    }
    self->pos_x += missile->vel_x * DT;
    self->pos_y += missile->vel_y * DT;
}

static void check_collision(gameobject_t *self,
    struct game_info *game, struct sfml_info *prog)
{
    struct missile_s *missile = self->object;
    gameobject_t *target;
    int i;
    sfFloatRect missile_bounds;
    sfFloatRect target_bounds;
    sfFloatRect overlap;

    (void)prog;
    missile_bounds = sfSprite_getGlobalBounds(self->sprite.sprite);
    for (i = 0; i < game->nb_objects; i++) {
        target = game->objects[i];
        if (target->type != 2)
            continue;
        target_bounds = sfSprite_getGlobalBounds(target->sprite.sprite);
        if (!sfFloatRect_intersects(&missile_bounds, &target_bounds, &overlap))
            continue;
        ((struct enemy *)target->object)->health = 0;
        missile->ttl = 0;
        break;
    }
}

void missile_logic(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    struct missile_s *missile = self->object;
    float angle_diff = 0;

    missile->ttl--;
    if (missile->ttl <= 0)
        return destroy_missile(game, self);
    spawn_smoke(game);
    if ((!missile->target) ||
        (missile->target_ptr && ((struct enemy *)(missile->target->object))->health <= 0)){
        missile->target = NULL;
        self->pos_x += missile->vel_x * DT;
        self->pos_y += missile->vel_y * DT;
        return;
    }
    angle_diff =
        wrap_angle(atan2f(missile->target->pos_y - self->pos_y,
            missile->target->pos_x - self->pos_x) - missile->angle);
    missile_move(self, missile, angle_diff);
    check_collision(self, game, prog);
}

void missile_render(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    struct missile_s *missile = self->object;
    sfSprite *sprite = self->sprite.sprite;

    sfSprite_setPosition(sprite, (sfVector2f){self->pos_x, self->pos_y});
    sfSprite_setRotation(sprite, missile->angle * 180.f / PI);
    sfRenderWindow_drawSprite(prog->window, sprite, NULL);
}
