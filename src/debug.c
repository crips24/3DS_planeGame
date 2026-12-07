/*
** EPITECH PROJECT, 2026
** hutner
** File description:
** usefull debug funcitons
*/

#include <stdarg.h>
#include <fcntl.h>
#include "hunter.h"
#include <stdio.h>

void debug_print(struct citro_info *prog, char *str, ...)
{
    va_list list;

    va_start(list, str);
    if (prog->debug)
        vprintf(str, list);
    va_end(list);
}

void fps_print(struct citro_info *prog)
{
    if (prog->showfps){
        // if (sfTime_asSeconds(sfClock_getElapsedTime(prog->fps_clock)) >=
        //     (float)1){
        //     printf("tps: %d fps: %d\n", prog->ticks, prog->frames);
        //     sfClock_restart(prog->fps_clock);
        //     prog->ticks = 0;
        //     prog->frames = 0;
        // }
    }
}
