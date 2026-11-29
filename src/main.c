/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** Main part of the project, handles (almost) everything CSFML
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Font.h>
#include <SFML/Graphics/Image.h>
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
#include <stdlib.h>
#include "libmy/strutils.h"
#include "libmy/printf.h"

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
    sfClock_destroy(prog->render_clock);
    sfClock_destroy(prog->fps_clock);
    sfView_destroy(prog->camera);
    sfView_destroy(prog->hud);
    sfClock_destroy(game->clock);
    sfImage_destroy(prog->icone);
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
    game->wave = 0;
    spawn_clouds(game);
    spawn_bonus(game);
}

static void setup(struct sfml_info *prog, struct game_info *game)
{
    sfVideoMode mode = {800, 800, 32};

    prog->icone = sfImage_createFromFile("assets/icone.png");
    prog->fps = sfSeconds((float)1 / (120 * 2));
    prog->ticks = 0;
    prog->frames = 0;
    prog->render_clock = sfClock_create();
    prog->fps_clock = sfClock_create();
    prog->scene = 0;
    prog->width = 800;
    prog->height = 800;
    prog->window = sfRenderWindow_create(mode, "My_superPlanegamethatDEFINITLY"
        "respects_my_hunter_spec",
        sfResize | sfClose, NULL);
    sfRenderWindow_setIcon(prog->window, sfImage_getSize(prog->icone).x, sfImage_getSize(prog->icone).y, sfImage_getPixelsPtr(prog->icone));
    prog->camera = sfView_createFromRect((sfFloatRect){0, 0, 800, 800});
    prog->font = sfFont_createFromFile("assets/font.ttf");
    prog->hud = sfView_createFromRect((sfFloatRect){0, 0, 800, 800});
    sfView_zoom(prog->camera, 0.25f);
    setup_objects(game);
    game->lost = 0;
    game->tick_speed = sfSeconds((float)1 / 60);
    game->clock = sfClock_create();
    game->map_width = 4000;
    game->map_height = 4000;
    game->score = 0;
    game->nb_enemies = 0;
    game->cam_x = 0;
    game->cam_y = 1;
    game->shake_step = -1;
    spawn_start_objects(game);
}

static void window_stuff(struct sfml_info *prog)
{
    sfVector2f size = {800, 800};
    float factor;

    while (sfRenderWindow_pollEvent(prog->window, &prog->event)){
        if ((prog->event.type == sfEvtClosed ||
                sfKeyboard_isKeyPressed(sfKeyEscape)))
            sfRenderWindow_close(prog->window);
    }
    if (prog->event.type == sfEvtResized) {
        size.x = (float)prog->event.size.width;
        size.y = (float)prog->event.size.height;
        prog->height = size.y;
        prog->width = size.x;
        sfView_setSize(prog->camera, size);
        factor = (500/size.x);
        sfView_zoom(prog->camera, factor);

        size.x = (float)prog->event.size.width;
        size.y = (float)prog->event.size.height;
        prog->height = size.y;
        prog->width = size.x;
        sfView_setSize(prog->hud, size);
        sfView_setCenter(prog->hud, (sfVector2f){size.x / 2, size.y / 2});
    }
}

static int handle_args(struct sfml_info *prog, int argc, char **argv)
{
    if (argc == 2 && my_strcmp("-h", argv[1]) == 0){
        my_printf("My hunter, a game,\ncontrols:\n    Z thrust\n    "
            "Q turn left\n    D turn right\n    Lshift fire missiles\n"
            "space/mouse1 fire gun\n");
        return 1;
    }
    prog->debug = argv[argc - 1][0] == 'd';
    prog->showfps = argv[argc - 1][0] == 'f';
    return 0;
}

int main(int argc, char **argv)
{
    struct sfml_info prog = {0};
    struct game_info game = {0}; 

    if (handle_args(&prog, argc, argv))
        return 0;
    setup(&prog, &game);
    while (sfRenderWindow_isOpen(prog.window)){
        window_stuff(&prog);
        if (prog.scene == 0)
            prog.scene = 1;
        if (prog.scene == 1)
            game_loop(&prog, &game);
    }
    sfRenderWindow_destroy(prog.window);
    sfFont_destroy(prog.font);
    free_everyhting(&prog, &game);
}
