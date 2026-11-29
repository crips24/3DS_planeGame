/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** functions for the player
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Color.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Clock.h>
#include <SFML/System/Time.h>
#include <SFML/System/Types.h>
#include <SFML/Window/Keyboard.h>
#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <fcntl.h>
#include "hunter.h"
#include <stdlib.h>
#include "libmy/printf.h"

void player_free(struct sfml_info *prog, gameobject_t *self)
{
    (void)prog;
    sfSprite_destroy(self->sprite.sprite);
    free(self->object);
    free(self);
}

static int am_i_out_of_bounds(struct game_info *game, gameobject_t *self)
{
    return self->pos_x < 0 || self->pos_y < 0 || self->pos_x > game->map_width || self->pos_y > game->map_height;
}

static void out_of_bounds_behaviour(struct game_info *game, gameobject_t *self)
{
    struct player_s *plane = self->object;

    if (self->pos_x < 0){
        if (plane->angle < 0)
            plane->angle += plane->rot_rate * DT;
        else
            plane->angle -= plane->rot_rate * DT;
        return;
    }
    if (self->pos_x > game->map_width ){
        if (plane->angle > 0)
            plane->angle += plane->rot_rate * DT;
        else
            plane->angle -= plane->rot_rate * DT;
        return;
    }
    if (self->pos_y < 0){
        if (plane->angle > - PI / 2 && plane->angle < PI /2)
            plane->angle += plane->rot_rate * DT;
        else
            plane->angle -= plane->rot_rate * DT;
        return;
    }
    if (self->pos_y > game->map_height){
        if (plane->angle > - PI / 2 && plane->angle < PI /2)
            plane->angle -= plane->rot_rate * DT;
        else
            plane->angle += plane->rot_rate * DT;
        return;
    }

}

void player_setup(struct player_s *plane)
{
    plane->health = 10;
    plane->angle = 0.f;
    plane->vel_x = 0.f;
    plane->vel_y = 0.f;
    plane->rot_rate = 6.0f;
    plane->acceleration = 1320.f;
    plane->max_speed = 220.f;
    plane->smoke_delay = 0;
    plane->target_ptr = NULL;
    plane->target = NULL;
    plane->fired = 0;
    plane->missiles = NBMISSILES * MISSILESCDOWN;
}

static void angle_to_frame(float angle, int *frame, float *residual)
{
    float deg = angle * 180.f / PI;
    int step = (int)lroundf(-deg / 90.f);

    *frame = ((step % 4) + 4) % 4;
    *residual = deg + step * 90.f;
}

void player_render(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->objects[0];
    struct player_s *plane = self->object;
    sfSprite *sprite = self->sprite.sprite;
    int frame = 0;
    float residual = 0.f;

    angle_to_frame(plane->angle, &frame, &residual);
    sfSprite_setTextureRect(sprite,
        (sfIntRect){frame * self->sprite.scale_x, 0,
            self->sprite.scale_x, self->sprite.scale_y});
    sfSprite_setPosition(sprite, (sfVector2f){self->pos_x, self->pos_y});
    sfSprite_setRotation(sprite, residual);
    sfRenderWindow_drawSprite(prog->window, sprite, NULL);
}

static int player_controls(struct player_s *plane, gameobject_t *self, struct game_info *game)
{
    int thrusting = sfKeyboard_isKeyPressed(sfKeyZ) || am_i_out_of_bounds(game, self);

    my_printf("%f\n", plane->angle);
    out_of_bounds_behaviour(game, self);
    if (sfKeyboard_isKeyPressed(sfKeyQ) && !am_i_out_of_bounds(game, self))
        plane->angle -= plane->rot_rate * DT;
    if (sfKeyboard_isKeyPressed(sfKeyD) && !am_i_out_of_bounds(game, self))
        plane->angle += plane->rot_rate * DT;
    if (plane->angle > PI)
        plane->angle -= 2.f * PI;
    else if (plane->angle < -PI)
        plane->angle += 2.f * PI;
    if (thrusting) {
        plane->vel_x += cosf(plane->angle) * plane->acceleration * DT;
        plane->vel_y += sinf(plane->angle) * plane->acceleration * DT;
    }
    return thrusting;
}

static void latteral_mov(struct game_info *game,
    struct player_s *plane, int *thrusting)
{
    float side_x = 0.f;
    float side_y = 0.f;
    float forward = 0.f;
    float cx = cosf(plane->angle);
    float cy = sinf(plane->angle);

    if (*thrusting) {
        forward = plane->vel_x * cx + plane->vel_y * cy;
        side_x = plane->vel_x - forward * cx;
        side_y = plane->vel_y - forward * cy;
        side_x *= expf(-LATERAL_DAMP * DT);
        side_y *= expf(-LATERAL_DAMP * DT);
        plane->vel_x = forward * cx + side_x;
        plane->vel_y = forward * cy + side_y;
        spawn_smoke(game);
    }
}

static gameobject_t **find_closest_enemy(struct game_info *game,
    gameobject_t *self)
{
    float closest_dist = FLT_MAX;
    float curr_dist = 0;
    float distance_x = 0;
    float distance_y = 0;
    gameobject_t **found = NULL;

    for (int i = 1; game->objects[i] != NULL; i++){
        if (game->objects[i]->type != 2)
            continue;
        if (((struct enemy *)(game->objects[i]->object))->health <= 0){
            continue;
        }
        distance_x = game->objects[i]->pos_x - self->pos_x;
        distance_y = game->objects[i]->pos_y - self->pos_y;
        curr_dist = sqrtf(distance_x * distance_x + distance_y * distance_y);
        if (curr_dist < closest_dist){
            closest_dist = curr_dist;
            found = &game->objects[i];
        }
    }
    return found;
}

static void radar(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->objects[0];
    struct player_s *plane = self->object;

    plane->missiles = plane->missiles >= MISSILESCDOWN*NBMISSILES ? MISSILESCDOWN*NBMISSILES : plane->missiles + 1;
    if ((!plane->target) || (plane->target != *plane->target_ptr) || (plane->target && ((struct enemy *)(plane->target->object))->health <= 0)){
        plane->target_ptr = find_closest_enemy(game, self);
        if (plane->target_ptr)
            plane->target = *plane->target_ptr;
        else
            plane->target = NULL;
    }
    if (sfKeyboard_isKeyPressed(sfKeyLShift) &&
        plane->fired != 1 && plane->missiles >= MISSILESCDOWN){
        missile_spawn(prog, game);
        plane->missiles -= MISSILESCDOWN;
        plane->fired = 1;
    } else if (!sfKeyboard_isKeyPressed(sfKeyLShift))
        plane->fired = 0;
}

void player_logic(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->objects[0];
    struct player_s *plane = self->object;
    float speed = 0.f;
    int thrusting = 0;

    (void)prog;
    thrusting = player_controls(plane, self, game);
    latteral_mov(game, plane, &thrusting);
    if (!thrusting)
        plane->vel_y += GRAVITY * DT;
    plane->vel_y *= powf(DRAG, DT);
    speed = sqrtf(plane->vel_x * plane->vel_x + plane->vel_y * plane->vel_y);
    if (speed > plane->max_speed) {
        plane->vel_x *= plane->max_speed / speed;
        plane->vel_y *= plane->max_speed / speed;
    }
    self->pos_x += plane->vel_x * DT;
    self->pos_y += plane->vel_y * DT;
    bullet_fire(prog, game);
    radar(prog, game);
}
