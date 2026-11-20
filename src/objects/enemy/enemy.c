/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** functions for the player
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Buffer.h>
#include <SFML/System/Clock.h>
#include <SFML/System/Time.h>
#include <SFML/System/Types.h>
#include <SFML/Window/Keyboard.h>
#include <math.h>
#include <stdarg.h>
#include <fcntl.h>
#include "hunter.h"
#include <stdio.h>
#include <stdlib.h>
#include "libmy/printf.h"

static void destroy_enemy(struct game_info *game, gameobject_t **obj_ptr)
{
    int i = 0;
    gameobject_t *obj = *obj_ptr;

    while (game->objects[i] != obj)
        i++;
    sfSprite_destroy(obj->sprite.sprite);
    free(obj->object);
    obj->object = NULL;
    free(obj);
    *obj_ptr = NULL;
    for (; game->objects[i]; i++)
        game->objects[i] = game->objects[i + 1];
    game->nb_objects--;
}

void enemy_free(struct sfml_info *prog, gameobject_t *self)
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

static void spawn_enemy_bullet(struct game_info *game, gameobject_t *enemy_obj,
    struct enemy *e)
{
    gameobject_t *obj = create_object(game, 3);
    struct bullet *bullet;

    if (!obj)
        return;
    bullet = obj->object;
    obj->pos_x = enemy_obj->pos_x;
    obj->pos_y = enemy_obj->pos_y;
    bullet->ttl = BULLET_TTL * 8;
    bullet->angle = e->angle;
    bullet->speed = BULLET_SPEED / 2;
    bullet->vel_x = cosf(bullet->angle) * bullet->speed;
    bullet->vel_y = sinf(bullet->angle) * bullet->speed;
    bullet->hostile = 1;
}

void enemy_spawn(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *obj = create_object(game, 2);
    struct enemy *enemy;

    (void)prog;
    if (!obj)
        return;
    game->nb_enemies++;
    enemy = obj->object;
    enemy->health = 3;
    obj->pos_x = (rand() % 400) + game->objects[0]->pos_x;
    obj->pos_y = (rand() % 400) + game->objects[0]->pos_y;
    enemy->angle = 0.f;
    enemy->fire_cooldown = 0;
    enemy->angle = 0.f;
    enemy->vel_x = 0.f;
    enemy->vel_y = 0.f;
    enemy->rot_rate = 5.0f;
    enemy->acceleration = 720.f;
    enemy->max_speed = 180.f;
}

static void enemy_movement(struct enemy *enemy, float angle_diff)
{
    float to_turn = 0.f;
    float speed = 0.f;

    if (enemy->health <= 0)
        return;
    if (fabsf(angle_diff) > MIN_ANGLE) {
        to_turn = fminf(enemy->rot_rate * DT, fabsf(angle_diff));
        enemy->angle += (angle_diff > 0.f) ? to_turn : -to_turn;
        enemy->angle = wrap_angle(enemy->angle);
    }
    enemy->vel_x += cosf(enemy->angle) * enemy->acceleration * DT;
    enemy->vel_y += sinf(enemy->angle) * enemy->acceleration * DT;
    speed = sqrtf(enemy->vel_x * enemy->vel_x + enemy->vel_y * enemy->vel_y);
    if (speed > enemy->max_speed) {
        enemy->vel_x *= enemy->max_speed / speed;
        enemy->vel_y *= enemy->max_speed / speed;
    }
}

static void check_dead(struct sfml_info *prog,
    struct game_info *game, gameobject_t *self)
{
    struct enemy *enemy = self->object;

    (void)prog;
    if (enemy->health <= 0){
        spawn_smoke(game);
        enemy->max_speed--;
    }
    if (enemy->max_speed <= 140){
        game->score += 100;
        game->nb_enemies--;
        destroy_enemy(game, &self);
    }
}

void enemy_logic(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    struct enemy *enemy = self->object;
    gameobject_t *player_object = game->objects[0];
    float distance_x = player_object->pos_x - self->pos_x;
    float distance_y = player_object->pos_y - self->pos_y;
    float dist = sqrtf(distance_x * distance_x + distance_y * distance_y);
    float angle_diff =
        wrap_angle(atan2f(distance_y, distance_x) - enemy->angle);

    if (enemy->fire_cooldown > 0)
        enemy->fire_cooldown--;
    enemy_movement(enemy, angle_diff);
    self->pos_x += enemy->vel_x * DT;
    self->pos_y += enemy->vel_y * DT;
    if (dist < 300. && fabsf(angle_diff) <= MIN_ANGLE
        && enemy->fire_cooldown == 0) {
        spawn_enemy_bullet(game, self, enemy);
        enemy->fire_cooldown = 60;
    }
    check_dead(prog, game, self);
}

void enemy_render(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    struct enemy *enemy = self->object;
    sfSprite *sprite = self->sprite.sprite;

    sfSprite_setPosition(sprite, (sfVector2f){self->pos_x, self->pos_y});
    sfSprite_setRotation(sprite, enemy->angle * 180.f / PI);
    if (enemy->health <= 0)
        sfSprite_setColor(sprite, (sfColor){75, 75, 75, 255});
    else if (self == ((struct player_s *)(game->objects[0]->object))->target)
        sfSprite_setColor(sprite, (sfColor){255, 0, 0, 255});
    else
        sfSprite_setColor(sprite, (sfColor){255, 255, 255, 255});
    sfRenderWindow_drawSprite(prog->window, sprite, NULL);
}
