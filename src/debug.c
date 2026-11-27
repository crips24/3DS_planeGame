/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** usefull debug funcitons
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

void debug_print(struct sfml_info *prog, char *str, ...)
{
    va_list list;

    va_start(list, str);
    if (prog->debug)
        my_vprintf(str, list);
    va_end(list);
}

void fps_print(struct sfml_info *prog)
{
    if (prog->showfps){
        if (sfTime_asSeconds(sfClock_getElapsedTime(prog->fps_clock)) >=
            (float)1){
            my_printf("tps: %d fps: %d\n", prog->ticks, prog->frames);
            sfClock_restart(prog->fps_clock);
            prog->ticks = 0;
            prog->frames = 0;
        }
    }
}
