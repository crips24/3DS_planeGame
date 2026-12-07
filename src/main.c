/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** Main part of the project, handles (almost) everything
*/

#include <stdarg.h>
#include <fcntl.h>
#include "hunter.h"
#include <stdio.h>
#include <stdlib.h>
#include <citro2d.h>

static void free_templates(struct game_info *game)
{
    gameobject_t *tmpl = NULL;

    for (int i = 0; i < 256; i++) {
        tmpl = game->object_types[i];
        if (!tmpl)
            continue;
        // sfSprite_destroy(tmpl->sprite.sprite);
        // sfTexture_destroy(tmpl->sprite.texture);
        free(tmpl->object);
        free(tmpl);
    }
}

static void free_everyhting(struct citro_info *prog, struct game_info *game)
{
    // sfClock_destroy(prog->render_clock);
    // sfClock_destroy(prog->fps_clock);
    // sfView_destroy(prog->camera);
    // sfView_destroy(prog->hud);
    // sfClock_destroy(game->clock);
    // sfImage_destroy(prog->icone);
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
    // spawn_clouds(game);
    // spawn_bonus(game);
}

static void setup(struct citro_info *prog, struct game_info *game)
{
	romfsInit();
	gfxInitDefault();
	C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
	C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
	C2D_Prepare();
	consoleInit(GFX_BOTTOM, NULL);

    prog->fps = SYSTICK_HZ / 60;
    prog->ticks = 0;
    prog->frames = 0;
    prog->scene = 0;
    prog->width = 800;
    prog->height = 800;
    prog->top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    setup_objects(game);
    prog->last_frame = 0;

    game->last_tick = 0;
    game->lost = 0;
    game->tick_speed = SYSTICK_HZ / 60;
    game->map_width = 4000;
    game->map_height = 4000;
    game->score = 0;
    game->nb_enemies = 0;
    game->cam_x = 0;
    game->cam_y = 1;
    game->shake_step = -1;
    
    spawn_start_objects(game);
}

static int handle_args(struct citro_info *prog, int argc, char **argv)
{
    if (argc == 2 && strcmp("-h", argv[1]) == 0){
        printf("My hunter, a game,\ncontrols:\n    Z thrust\n    "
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
    struct citro_info prog = {0};
    struct game_info game = {0}; 

    setup(&prog, &game);
    while (aptMainLoop()){
        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
		C2D_TargetClear(prog.top, C2D_Color32f(0.0f, 0.0f, 0.0f, 1.0f));
		C2D_SceneBegin(prog.top);
        game_loop(&prog, &game);
        C3D_FrameEnd(0);
    }
    free_everyhting(&prog, &game);
    C2D_Fini();
	C3D_Fini();
	gfxExit();
	romfsExit();
	return 0;
}
