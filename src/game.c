/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** core of the game logic
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/Graphics/View.h>
#include <SFML/System/Clock.h>
#include <SFML/System/Time.h>
#include <SFML/System/Types.h>
#include <SFML/Window/Keyboard.h>
#include <SFML/Window/WindowBase.h>
#include <stdarg.h>
#include <fcntl.h>
#include "hunter.h"
#include <stdio.h>
#include "libmy/printf.h"

static float clamp_axis(float target, float half_view, float map_size)
{
    if (map_size <= 2 * half_view)
        return map_size / 2;
    if (target < half_view)
        return half_view;
    if (target > map_size - half_view)
        return map_size - half_view;
    return target;
}

static void follow_object(struct sfml_info *prog, struct game_info *game,
    gameobject_t *object)
{
    sfVector2f size = sfView_getSize(prog->camera);
    sfVector2f center = {
        clamp_axis(object->pos_x, size.x / 2.f, (float)game->map_width),
        clamp_axis(object->pos_y, size.y / 2.f, (float)game->map_height)
    };

    sfView_setCenter(prog->camera, center);
}

void run_logic(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *obj = NULL;

    for (int i = 0; game->objects[i]; i++) {
        obj = game->objects[i];
        game->current = obj;
        obj->logic(prog, game);
        if (game->objects[i] != obj)
            i--;
    }
}

void render(struct sfml_info *prog, struct game_info *game)
{
    for (int i = 0; game->objects[i]; i++){
        game->current = game->objects[i];
        game->objects[i]->render(prog, game);
    }
}

void tick(struct sfml_info *prog, struct game_info *game)
{
    (void)prog;
    if (sfTime_asMilliseconds(game->elapsed_time) >=
        sfTime_asMilliseconds(game->tick_speed)){
        sfClock_restart(game->clock);
        run_logic(prog, game);
        if (sfKeyboard_isKeyPressed(sfKeyTab))
            enemy_spawn(prog, game);
    }
}

static void spawn_wave(struct sfml_info *prog, struct game_info *game)
{
    for (int i = 0; i <= game->wave * 2; i++)
        enemy_spawn(prog, game);
    game->wave++;
}

void game_loop(struct sfml_info *prog, struct game_info *game)
{
    tick(prog, game);
    sfRenderWindow_clear(prog->window, sfBlack);
    follow_object(prog, game, game->objects[0]);
    sfRenderWindow_setView(prog->window, prog->camera);
    render(prog, game);
    game->elapsed_time = sfClock_getElapsedTime(game->clock);
    sfRenderWindow_display(prog->window);
    if (game->nb_enemies <= 0)
        spawn_wave(prog, game);
    if (((struct player_s *)game->objects[0]->object)->health <= 0)
        game->lost = 1;
    if (game->lost){
        sfRenderWindow_close(prog->window);
        my_printf("Game over!\nyou reached wave %d "
            "with a score of: %d\n", game->wave, game->score);
    }
}
