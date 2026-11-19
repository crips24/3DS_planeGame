/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** functions for the clouds
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Clock.h>
#include <SFML/System/Time.h>
#include <SFML/System/Types.h>
#include <SFML/Window/Keyboard.h>
#include <stdarg.h>
#include <fcntl.h>
#include "hunter.h"
#include "libmy/printf.h"
#include <stdlib.h>

void cloud_free(struct sfml_info *prog, gameobject_t *self)
{
    (void)prog;
    sfSprite_destroy(self->sprite.sprite);
    free(self->object);
    free(self);
}

void spawn_clouds(struct game_info *game)
{
    gameobject_t *cloud = NULL;

    for (int i = 0; i < NUM_CLOUD; i++) {
        cloud = create_object(game, 0);
        if (!cloud)
            return;
        cloud->pos_x = (float)(rand() % game->map_width);
        cloud->pos_y = (float)(rand() % game->map_height);
    }
}

void cloud_render(struct sfml_info *prog, struct game_info *game)
{
    gameobject_t *self = game->current;
    sfSprite *sprite = self->sprite.sprite;

    sfSprite_setPosition(sprite, (sfVector2f){self->pos_x, self->pos_y});
    sfRenderWindow_drawSprite(prog->window, sprite, NULL);
}
