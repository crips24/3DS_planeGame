// /*
// ** EPITECH PROJECT, 2026
// ** hutner
// ** File description:
// ** functions for the HUD
// */

// #include <SFML/Graphics.h>
// #include <SFML/Graphics/RenderWindow.h>
// #include <SFML/Graphics/Sprite.h>
// #include <SFML/Graphics/Types.h>
// #include <SFML/System/Clock.h>
// #include <SFML/System/Time.h>
// #include <SFML/System/Types.h>
// #include <SFML/System/Vector2.h>
// #include <SFML/Window/Keyboard.h>
// #include <SFML/Window/Mouse.h>
// #include <complex.h>
// #include <stdarg.h>
// #include <fcntl.h>
// #include "hunter.h"
// #include <stdlib.h>
// #include <string.h>

// static void append_uint(char *dest, unsigned int u)
// {
//     char digit[2];

//     if (u >= 10)
//         append_uint(dest, u / 10);
//     digit[0] = '0' + u % 10;
//     digit[1] = '\0';
//     strcat(dest, digit);
// }

// static sfText *make_text(struct citro_info *prog)
// {
//     sfText *text = sfText_create();

//     if (!text)
//         return NULL;
//     sfText_setFont(text, prog->font);
//     sfText_setCharacterSize(text, 24);
//     sfText_setFillColor(text, sfWhite);
//     return text;
// }

// static void draw_score(struct game_info *game, struct citro_info *prog,
//     sfText *text)
// {
//     char buf[64];
//     sfVector2f pos;

//     strcpy(buf, "Score: ");
//     append_uint(buf, (unsigned int)game->score);
//     sfText_setString(text, buf);
//     pos.x = 10.0f;
//     pos.y = 10.0f;
//     sfText_setPosition(text, pos);
//     sfRenderWindow_drawText(prog->window, text, NULL);
// }

// static void draw_hp(struct game_info *game, struct citro_info *prog,
//     sfText *text)
// {
//     char buf[64];
//     sfVector2f pos;
//     sfFloatRect bounds;
//     struct player_s *player = NULL;
//     int hp = 0;

//     if (game->objects[0] && game->objects[0]->object) {
//         player = (struct player_s *)game->objects[0]->object;
//         hp = player->health;
//     }
//     strcpy(buf, "HP: ");
//     append_uint(buf, (unsigned int)hp);
//     sfText_setString(text, buf);
//     bounds = sfText_getLocalBounds(text);
//     pos.x = (float)prog->width - bounds.width - bounds.left - 10.0f;
//     pos.y = (float)prog->height - bounds.height - bounds.top - 10.0f;
//     sfText_setPosition(text, pos);
//     sfRenderWindow_drawText(prog->window, text, NULL);
// }

// static void draw_missiles(struct game_info *game, struct citro_info *prog,
//     sfText *text)
// {
//     char buf[64];
//     sfVector2f pos;
//     sfFloatRect bounds;
//     struct player_s *player = NULL;
//     int missiles = 0;

//     if (game->objects[0] && game->objects[0]->object) {
//         player = (struct player_s *)game->objects[0]->object;
//         missiles = player->missiles / 60;
//     }
//     strcpy(buf, "Missiles: ");
//     append_uint(buf, (unsigned int)missiles);
//     sfText_setString(text, buf);
//     bounds = sfText_getLocalBounds(text);
//     pos.x = (float)prog->width - bounds.width - bounds.left - 10.0f;
//     pos.y = 10.0f;
//     sfText_setPosition(text, pos);
//     sfRenderWindow_drawText(prog->window, text, NULL);
// }

// void draw_hud(struct game_info *game, struct citro_info *prog)
// {
//     sfText *text = make_text(prog);

//     if (!text){
//             return;
//     }
//     draw_score(game, prog, text);
//     draw_hp(game, prog, text);
//     draw_missiles(game, prog, text);
//     sfText_destroy(text);
// }
