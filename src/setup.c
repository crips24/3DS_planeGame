/*
** EPITECH PROJECT, 2026
** hunter
** File description:
** Main part of the project, handles (almost) everything
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "hunter.h"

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
    char path[256];
    sprintf(path, "romfs:/%s", filename);
    FILE *file = fopen(path, "r");
    char buffer[256];
    int i = 0;

    if (!file)
        return 84;
    while (i < 4 && fgets(buffer, sizeof(buffer), file) != NULL) {
        if (sizeof(buffer) > 8) {
            specs[i] = getnbr(buffer + 8);
            printf(" i read this ! %d\n", specs[i]);
            i++;
        }
    }

    fclose(file);
    return (i == 4) ? 0 : 84;
}

static C2D_SpriteSheet load_sheet(const char *filename)
{
    char path[256];

    snprintf(path, sizeof(path), "romfs:/gfx/%s.t3x", filename);
    return C2D_SpriteSheetLoad(path);
}

static int init_sprite_data(gameobject_t *object,
    int object_attributes[4], const char *filename)
{
    object->sprite.sheet = load_sheet(filename);
    if (!object->sprite.sheet)
        return 84;

    object->sprite.scale_x = object_attributes[0];
    object->sprite.scale_y = object_attributes[1];
    object->sprite.num_frames = object_attributes[2];
    object->sprite.curr_anim_frame = 0;

    C2D_SpriteFromSheet(&object->sprite.sprite, object->sprite.sheet, 0);
    C2D_SpriteSetCenter(&object->sprite.sprite, 0.5f, 0.5f);
    C2D_SpriteSetPos(&object->sprite.sprite, -100, -100);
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
        printf("somethin went wrong mallocing object of type %d\n", object_attributes[3]);
        free(object);
        return NULL;
    }
    if (init_sprite_data(object, object_attributes, filename) != 0) {
        printf("somethin went wrong initializing sprite data\n");
        free(object->object);
        free(object);
        return NULL;
    }
    return object;
}

void link_object_stuff(gameobject_t *object, int object_attributes[4])
{
    void (*render_functions[])(struct citro_info *, struct game_info *) = {
        cloud_render, player_render, enemy_render, bullet_render,
        smoke_render, missile_render, bonus_render
    };
    void (*free_functions[])(struct citro_info *, gameobject_t *) = {
        cloud_free, player_free, enemy_free, bullet_free,
        smoke_free, missile_free, bonus_free
    };
    void (*logic_functions[])(struct citro_info *, struct game_info *) = {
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
        "plane", "cloud",
        "bullet", "enemy",
        "smoke", "missile",
        "bonuses", NULL
    };
    int object_attributes[4] = {7, 7, 7 ,7};
    gameobject_t *object;
    

    for (int i = 0; files[i]; i++) {
        if (read_object_file(files[i], object_attributes) != 0){
            printf("somethin went wrong reading object files\n");
            continue;
        }
        object = create_specs(object_attributes[3], object_attributes,
            files[i]);
        if (!object){
            printf("somethin went wrong creating specs\n");
            continue;
        }
        link_object_stuff(object, object_attributes);
        game->object_types[object_attributes[3]] = object;
    }
}

static int init_instance(gameobject_t *object, gameobject_t *tmpl, int type)
{
    *object = *tmpl;
    object->object = malloc(object_size(type));
    if (!object->object)
        return 84;
    return 0;
}

gameobject_t *create_object(struct game_info *game, int type)
{
    gameobject_t *tmpl = game->object_types[type];
    gameobject_t *object = NULL;
    // printf("i'm creating it %d\n", game->nb_objects);

    if (!tmpl){
        printf("failed to create template type %d\n", type);
        return NULL;
    }
    if (game->nb_objects >= 2048){
        printf("object array full !!\n");
        return NULL;
    }
    object = malloc(sizeof(gameobject_t));
    if (!object){
        return NULL;
    }
    if (init_instance(object, tmpl, type) != 0) {
        free(object);
        return NULL;
    }
    game->objects[game->nb_objects] = object;
    game->nb_objects++;
    return object;
}
