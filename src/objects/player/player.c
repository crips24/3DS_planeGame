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
#include <math.h>
#include <stdarg.h>
#include <fcntl.h>
#include "hunter.h"
#include <stdio.h>
#include "libmy/printf.h"


void player_setup(struct player *plane)
{
    plane->angle = 0.f;
    plane->vel_x = 0.f;
    plane->vel_y = 0.f;
    plane->rot_rate = 6.0f;
    plane->acceleration = 1320.f;
    plane->max_speed = 220.f;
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
    struct player *plane = self->object;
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

int player_controls(struct player *plane)
{
    int thrusting = sfKeyboard_isKeyPressed(sfKeyZ);

    if (sfKeyboard_isKeyPressed(sfKeyQ))
        plane->angle -= plane->rot_rate * DT;
    if (sfKeyboard_isKeyPressed(sfKeyD))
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

static void latteral_mov(struct player *plane, int *thrusting)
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
    }
}

void player_logic(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->objects[0];
    struct player *plane = self->object;
    float speed = 0.f;
    int thrusting = 0;

    (void)prog;
    thrusting = player_controls(plane);
    latteral_mov(plane, &thrusting);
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
}
