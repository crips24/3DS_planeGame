/*
** EPITECH PROJECT, 2026
** hunter
** File description:
** Main part of the project, handles (almost) everything CSFML
*/

#include <SFML/Graphics.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "hunter.h"
#include "libmy/printf.h"

void dummy_render(struct sfml_info *prog, struct game_info *game)
{
    (void)prog;
    (void)game;
    debug_print(prog, "something proablby went wrong or"
        " i'm just a really cool placeholder\n");
}

void dummy_logic(struct sfml_info *prog, struct game_info *game)
{
    (void)prog;
    (void)game;
    debug_print(prog, "hmmm, this logic isn't defined yet\n");
}

void dummy_free(struct sfml_info *prog, struct game_info *game)
{
    (void)prog;
    (void)game;
    debug_print(prog, "hippity hoppity nothing of use was freed\n");
}

static int read_object_file(const char *filename, int specs[4])
{
    FILE *file = fopen(filename, "r");

    if (!file)
        return 84;
    for (int i = 0; i < 4; i++) {
        if (fscanf(file, "%d", &specs[i]) != 1) {
            fclose(file);
            return 84;
        }
    }
    fclose(file);
    return 0;
}

static sfTexture *load_texture(const char *filename)
{
    char *path = malloc(strlen(filename) + 5);
    sfTexture *texture = NULL;

    if (!path)
        return NULL;
    sprintf(path, "%s.png", filename);
    texture = sfTexture_createFromFile(path, NULL);
    free(path);
    return texture;
}

static void init_sprite(sfSprite *sprite, int width, int height)
{
    sfSprite_setOrigin(sprite,
        (sfVector2f){width / 2.0f, height / 2.0f});
    sfSprite_setPosition(sprite, (sfVector2f){-100, -100});
}

static int init_sprite_data(gameobject_t *object,
    int object_attributes[4], const char *filename)
{
    object->sprite.texture = load_texture(filename);
    if (!object->sprite.texture)
        return 84;
    object->sprite.sprite = sfSprite_create();
    if (!object->sprite.sprite) {
        sfTexture_destroy(object->sprite.texture);
        return 84;
    }
    object->sprite.scale_x = object_attributes[0];
    object->sprite.scale_y = object_attributes[1];
    object->sprite.num_frames = object_attributes[2];
    object->sprite.curr_anim_frame = 0;
    sfSprite_setTexture(object->sprite.sprite, object->sprite.texture, sfTrue);
    sfSprite_setTextureRect(object->sprite.sprite,
        (sfIntRect){0, 0, object_attributes[0], object_attributes[1]});
    init_sprite(object->sprite.sprite, object_attributes[0],
        object_attributes[1]);
    return 0;
}

static gameobject_t *create_specs(int type, int object_attributes[4],
    const char *filename)
{
    size_t sizes[] = {
        sizeof(struct lambda), sizeof(struct player),
        sizeof(struct enemy)
    };
    gameobject_t *object;

    object = malloc(sizeof(gameobject_t));
    if (!object)
        return NULL;
    object->object = malloc(sizes[type]);
    if (!object->object) {
        free(object);
        return NULL;
    }
    if (init_sprite_data(object, object_attributes, filename) != 0) {
        free(object->object);
        free(object);
        return NULL;
    }
    return object;
}

void link_object_stuff(struct game_info *game, int object_attributes[4], int i)
{
    void (*render_functions[])(struct sfml_info *, struct game_info *) = {
        player_render, cloud_render, dummy_render
    };
    void (*free_functions[])(struct sfml_info *, struct game_info *) = {
        dummy_free, dummy_free, dummy_free
    };
    void (*logic_functions[])(struct sfml_info *, struct game_info *) = {
        player_logic, dummy_logic, dummy_logic
    };

    game->objects[i]->render = render_functions[object_attributes[3]];
    game->objects[i]->free = free_functions[object_attributes[3]];
    game->objects[i]->logic = logic_functions[object_attributes[3]];
    game->objects[i]->type = object_attributes[3];
    game->objects[i]->pos_x = -100;
    game->objects[i]->pos_y = -100;
}

void setup_objects(struct game_info *game)
{
    const char *files[] = {"assets/player/plane", "assets/cloud/cloud", NULL};
    int object_attributes[4];

    for (int i = 0; files[i]; i++) {
        if (read_object_file(files[i], object_attributes) != 0)
            continue;
        game->objects[i] = create_specs(object_attributes[3],
            object_attributes, files[i]);
        if (!game->objects[i])
            continue;
        link_object_stuff(game, object_attributes, i);
    }
}
