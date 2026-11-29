/*
** EPITECH PROJECT, 2026
** myhunter
** File description:
** header file for the project
*/

#include <SFML/Graphics/Types.h>
#include <SFML/System.h>
#include <SFML/Graphics.h>

#ifndef HUNTER_H
    #define HUNTER_H
    #define GRAVITY 260.f
    #define DRAG 0.6f
    #define PI 3.14159265f
    #define LATERAL_DAMP 8.0f
    #define BULLET_TTL 30
    #define BULLET_SPEED 600.f
    #define NUM_CLOUD 500
    #define DT 1.0f / 60.0f
    #define MIN_ANGLE (10 * PI / 180.f)
    #define NBMISSILES 4
    #define MISSILESCDOWN 60
struct sprite_data {
    sfTexture *texture;
    sfSprite *sprite;
    float rotation;
    int scale_x;
    int scale_y;
    int curr_anim_frame;
    int num_frames;
};

struct game_info;
struct sfml_info;

typedef struct object_t_s {
    void (*setup)(struct sfml_info *, struct game_info *);
    void (*logic)(struct sfml_info *, struct game_info *);
    void (*render)(struct sfml_info *, struct game_info *);
    void (*free)(struct sfml_info *, struct object_t_s *self);
    struct sprite_data sprite;
    void *object;
    int type;
    float pos_x;
    float pos_y;
} gameobject_t;

struct lambda {

};

struct smoke {
    int ttl;
};

struct bullet {
    float ttl;
    float angle;
    float vel_x;
    float vel_y;
    float speed;
    int hostile;
};

struct player_s {
    gameobject_t **target_ptr;
    gameobject_t *target;
    int health;
    int ammo;
    int smoke_delay;
    int missiles;
    float rot_rate;
    float max_speed;
    float acceleration;
    float angle;
    float vel_x;
    float vel_y;
    int fired;
};

struct enemy {
    int health;
    int ammo;
    int fire_cooldown;
    int missiles;
    float rot_rate;
    float max_speed;
    float acceleration;
    float angle;
    float vel_x;
    float vel_y;
};

struct missile_s {
    gameobject_t **target_ptr;
    gameobject_t *target;
    float rot_rate;
    float max_speed;
    float acceleration;
    float angle;
    float vel_x;
    float vel_y;
    int ttl;
};

struct sfml_info {
    int width;
    int height;
    sfRenderWindow *window;
    sfImage *icone;
    sfEvent event;
    sfClock *render_clock;
    sfClock *fps_clock;
    sfView *camera;
    sfView *hud;
    sfFont *font;
    sfTime fps;
    int debug;
    int showfps;
    int scene;
    int ticks;
    int frames;
};

struct game_info {
    gameobject_t *object_types[256];
    gameobject_t *objects[8192];
    gameobject_t *current;
    sfClock *clock;
    int lost;
    sfTime tick_speed;
    sfTime elapsed_time;
    float cam_x;
    float cam_y;
    int map_width;
    int map_height;
    int nb_types;
    int nb_objects;
    int nb_enemies;
    int score;
    int wave;
    int shake_step;
};


void dummy_logic(struct sfml_info *prog, struct game_info *game);
void dummy_render(struct sfml_info *prog, struct game_info *game);
void dummy_free(struct sfml_info *prog, gameobject_t *self);


void debug_print(struct sfml_info *prog, char *str, ...);
void fps_print(struct sfml_info *prog);


void setup_objects(struct game_info *game);
gameobject_t *create_object(struct game_info *game, int type);

void game_loop(struct sfml_info *prog, struct game_info *game);
void draw_hud(struct game_info *game, struct sfml_info *prog);


void cloud_render(struct sfml_info *prog, struct game_info *game);
void spawn_clouds(struct game_info *game);
void cloud_free(struct sfml_info *prog, gameobject_t *self);

void player_setup(struct player_s *p);
void player_logic(struct sfml_info *prog, struct game_info *game);
void player_render(struct sfml_info *prog, struct game_info *game);
void player_free(struct sfml_info *prog, gameobject_t *self);

void bullet_fire(struct sfml_info *prog, struct game_info *game);
void bullet_logic(struct sfml_info *prog, struct game_info *game);
void bullet_render(struct sfml_info *prog, struct game_info *game);
void bullet_free(struct sfml_info *prog, gameobject_t *self);

void enemy_spawn(struct sfml_info *prog, struct game_info *game);
void enemy_logic(struct sfml_info *prog, struct game_info *game);
void enemy_render(struct sfml_info *prog, struct game_info *game);
void enemy_free(struct sfml_info *prog, gameobject_t *self);

void spawn_smoke(struct game_info *game);
void smoke_logic(struct sfml_info *prog, struct game_info *game);
void smoke_render(struct sfml_info *prog, struct game_info *game);
void smoke_free(struct sfml_info *prog, gameobject_t *self);

void missile_spawn(struct sfml_info *prog, struct game_info *game);
void missile_logic(struct sfml_info *prog, struct game_info *game);
void missile_render(struct sfml_info *prog, struct game_info *game);
void missile_free(struct sfml_info *prog, gameobject_t *self);

void spawn_bonus(struct game_info *game);
void bonus_logic(struct sfml_info *prog, struct game_info *game);
void bonus_render(struct sfml_info *prog, struct game_info *game);
void bonus_free(struct sfml_info *prog, gameobject_t *self);


#endif
