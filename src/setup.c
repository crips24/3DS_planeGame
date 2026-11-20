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
#include "libmy/computeutils.h"
#include "libmy/printf.h"

static size_t object_size(int type)
{
    size_t sizes[] = {
        sizeof(struct lambda), sizeof(struct player_s),
        sizeof(struct enemy), sizeof(struct bullet),
        sizeof(struct smoke), sizeof(struct missile_s),
        sizeof(struct lambda)
    };

    return sizes[type];
}

static int read_object_file(const char *filename, int specs[4])
{
    FILE *file = fopen(filename, "r");
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    int i = 0;

    if (!file)
        return 84;
    nread = getline(&line, &len, file);
    while (i < 4 && nread != -1) {
        specs[i] = my_getnbr(line + 8);
        i++;
        nread = getline(&line, &len, file);
    }
    free(line);
    fclose(file);
    return (i == 4) ? 0 : 84;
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
    if (!object->sprite.texture){
        return 84;
    }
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
    gameobject_t *object = malloc(sizeof(gameobject_t));

    if (!object)
        return NULL;
    object->object = malloc(object_size(type));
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

void link_object_stuff(gameobject_t *object, int object_attributes[4])
{
    void (*render_functions[])(struct sfml_info *, struct game_info *) = {
        cloud_render, player_render, enemy_render, bullet_render,
        smoke_render, missile_render, bonus_render
    };
    void (*free_functions[])(struct sfml_info *, gameobject_t *) = {
        cloud_free, player_free, enemy_free, bullet_free,
        smoke_free, missile_free, bonus_free
    };
    void (*logic_functions[])(struct sfml_info *, struct game_info *) = {
        dummy_logic, player_logic, enemy_logic, bullet_logic,
        smoke_logic, missile_logic, bonus_logic
    };
    int type = object_attributes[3];

    object->render = render_functions[type];
    object->free = free_functions[type];
    object->logic = logic_functions[type];
    object->type = type;
    object->pos_x = 100;
    object->pos_y = 100;
}

void setup_objects(struct game_info *game)
{
    const char *files[] = {
        "assets/player/plane", "assets/cloud/cloud",
        "assets/bullet/bullet", "assets/enemy/enemy",
        "assets/smoke/smoke", "assets/missile/missile",
        "assets/bonuses/bonuses", NULL
    };
    int object_attributes[4];
    gameobject_t *object;

    for (int i = 0; files[i]; i++) {
        if (read_object_file(files[i], object_attributes) != 0)
            continue;
        object = create_specs(object_attributes[3], object_attributes,
            files[i]);
        if (!object)
            continue;
        link_object_stuff(object, object_attributes);
        game->object_types[object_attributes[3]] = object;
    }
}

static int init_instance(gameobject_t *object, gameobject_t *tmpl, int type)
{
    *object = *tmpl;
    object->sprite.sprite = sfSprite_copy(tmpl->sprite.sprite);
    object->object = malloc(object_size(type));
    if (!object->sprite.sprite || !object->object) {
        free(object->object);
        return 84;
    }
    return 0;
}

gameobject_t *create_object(struct game_info *game, int type)
{
    gameobject_t *tmpl = game->object_types[type];
    gameobject_t *object = NULL;

    if (!tmpl || game->nb_objects >= 8192){
        my_printf("object array full !!\n");
        return NULL;
    }
    object = malloc(sizeof(gameobject_t));
    if (!object)
        return NULL;
    if (init_instance(object, tmpl, type) != 0) {
        free(object);
        return NULL;
    }
    game->objects[game->nb_objects] = object;
    game->nb_objects++;
    return object;
}
