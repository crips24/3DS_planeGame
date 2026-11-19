/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** Main part of the project, handles (almost) everything CSFML
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderWindow.h>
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
#include <stdlib.h>
#include "libmy/printf.h"

//sfView_setCenter(prog->camera, (sfVector2f){size.x / 2.f, size.y / 2.f});
void render(struct sfml_info *prog, struct game_info *game)
{
    sfVector2f size = {800, 800};

    for (int i = 0; game->objects[i]; i++){
        game->current = game->objects[i];
        game->objects[i]->render(prog, game);
    }
    if (prog->event.type == sfEvtResized) {
        size.x = (float)prog->event.size.width;
        size.y = (float)prog->event.size.height;
        sfView_setSize(prog->camera, size);
        sfView_zoom(prog->camera, 0.25f);
    }
}

void loop(struct sfml_info *prog, struct game_info *game)
{
    tick(prog, game);
    sfRenderWindow_clear(prog->window, sfBlack);
    follow_object(prog, game, game->objects[0]);
    sfRenderWindow_setView(prog->window, prog->camera);
    render(prog, game);
    game->elapsed_time = sfClock_getElapsedTime(game->clock);
    sfRenderWindow_display(prog->window);
    while (sfRenderWindow_pollEvent(prog->window, &prog->event)){
        if ((prog->event.type == sfEvtClosed ||
                sfKeyboard_isKeyPressed(sfKeyEscape)))
            sfRenderWindow_close(prog->window);
    }
    if (game->lost){
        sfRenderWindow_close(prog->window);
        my_printf("Game over!\n");
    }
}

static void free_templates(struct game_info *game)
{
    gameobject_t *tmpl = NULL;

    for (int i = 0; i < 256; i++) {
        tmpl = game->object_types[i];
        if (!tmpl)
            continue;
        sfSprite_destroy(tmpl->sprite.sprite);
        sfTexture_destroy(tmpl->sprite.texture);
        free(tmpl->object);
        free(tmpl);
    }
}

static void free_everyhting(struct sfml_info *prog, struct game_info *game)
{
    sfClock_destroy(prog->clock);
    sfView_destroy(prog->camera);
    sfClock_destroy(game->clock);
    for (int i = 0; game->objects[i]; i++){
        game->objects[i]->free(prog, game->objects[i]);
    }
    free_templates(game);
}

static void spawn_start_objects(struct game_info *game)
{
    gameobject_t *player = create_object(game, 1);

    if (player)
        player_setup(player->object);
    spawn_clouds(game);
}

static void setup(struct sfml_info *prog, struct game_info *game)
{
    sfVideoMode mode = {800, 800, 32};

    prog->clock = sfClock_create();
    prog->width = 800;
    prog->height = 800;
    prog->window = sfRenderWindow_create(mode, "snek",
        sfResize | sfClose, NULL);
    prog->camera = sfView_createFromRect((sfFloatRect){0, 0, 800, 800});
    sfView_zoom(prog->camera, 0.25f);
    setup_objects(game);
    game->lost = 0;
    game->tick_speed = sfSeconds((float)1 / 60);
    game->clock = sfClock_create();
    game->map_width = 4000;
    game->map_height = 4000;
    spawn_start_objects(game);
    enemy_spawn(prog, game);
}

int main(int argc, char **argv)
{
    struct sfml_info prog = {0};
    struct game_info game = {0};
    int frames = 1;

    prog.debug = argv[argc - 1][0] == 'd';
    prog.showfps = argv[argc - 1][0] == 'f';
    setup(&prog, &game);
    while (sfRenderWindow_isOpen(prog.window)){
        loop(&prog, &game);
        fps_print(&prog, &frames);
    }
    sfRenderWindow_destroy(prog.window);
    free_everyhting(&prog, &game);
}
