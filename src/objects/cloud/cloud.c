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
#include <stdlib.h>
#include <fcntl.h>
#include "libmy/listutils.h"
#include "hunter.h"
#include <stdio.h>
#include "libmy/printf.h"

//struct lambda *cloud = (struct lambda *)(game->objects[1]->object);
void cloud_render(struct sfml_info *prog, struct game_info *game)
{
    sfSprite *sprite = game->objects[1]->sprite.sprite;

    sfSprite_setPosition(sprite, (sfVector2f){100, 100});
    sfRenderWindow_drawSprite(prog->window, sprite, NULL);
}
