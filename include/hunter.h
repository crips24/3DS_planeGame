/*
** EPITECH PROJECT, 2026
** myhunter
** File description:
** header file for the project
*/

#ifndef HUNTER_H
    #include <citro2d.h>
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

    #define SYSTICK_HZ 268123480ULL

struct sprite_data {
    C2D_SpriteSheet sheet;
    C2D_Sprite sprite;
    float rotation;
    int scale_x;
    int scale_y;
    int curr_anim_frame;
    int num_frames;
};

struct game_info;
struct citro_info;

typedef struct object_t_s {
    void (*setup)(struct citro_info *, struct game_info *);
    void (*logic)(struct citro_info *, struct game_info *);
    void (*render)(struct citro_info *, struct game_info *);
    void (*free)(struct citro_info *, struct object_t_s *self);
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

struct citro_info {
    u32 kHeld;
    u32 kDown;
    int width;
    int height;
    C3D_RenderTarget *top;
    int debug;
    int showfps;
    int scene;
    int ticks;
    int frames;
    u64 last_frame;
    u64 fps;
};

struct game_info {
    gameobject_t *object_types[256];
    gameobject_t *objects[2048];
    gameobject_t *current;
    u64 last_tick;
    u64 tick_speed;
    u64 elapsed_time;
    int lost;
    float real_cam_x;
    float real_cam_y;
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

typedef struct rect_s{
    int pos_x;
    int pos_y;
    int height;
    int width;
} rect_t;

int getnbr(char const *str);

rect_t get_rekt (C2D_Sprite sprite);
int rect_intersect_check(rect_t rect1, rect_t rect2);

void dummy_logic(struct citro_info *prog, struct game_info *game);
void dummy_render(struct citro_info *prog, struct game_info *game);
void dummy_free(struct citro_info *prog, gameobject_t *self);


void debug_print(struct citro_info *prog, char *str, ...);
void fps_print(struct citro_info *prog);


void setup_objects(struct game_info *game);
gameobject_t *create_object(struct game_info *game, int type);

void game_loop(struct citro_info *prog, struct game_info *game);
void draw_hud(struct game_info *game, struct citro_info *prog);


void cloud_render(struct citro_info *prog, struct game_info *game);
void spawn_clouds(struct game_info *game);
void cloud_free(struct citro_info *prog, gameobject_t *self);

void player_setup(struct player_s *p);
void player_logic(struct citro_info *prog, struct game_info *game);
void player_render(struct citro_info *prog, struct game_info *game);
void player_free(struct citro_info *prog, gameobject_t *self);

void bullet_fire(struct citro_info *prog, struct game_info *game);
void bullet_logic(struct citro_info *prog, struct game_info *game);
void bullet_render(struct citro_info *prog, struct game_info *game);
void bullet_free(struct citro_info *prog, gameobject_t *self);

void enemy_spawn(struct citro_info *prog, struct game_info *game);
void enemy_logic(struct citro_info *prog, struct game_info *game);
void enemy_render(struct citro_info *prog, struct game_info *game);
void enemy_free(struct citro_info *prog, gameobject_t *self);

void spawn_smoke(struct game_info *game);
void smoke_logic(struct citro_info *prog, struct game_info *game);
void smoke_render(struct citro_info *prog, struct game_info *game);
void smoke_free(struct citro_info *prog, gameobject_t *self);

void missile_spawn(struct citro_info *prog, struct game_info *game);
void missile_logic(struct citro_info *prog, struct game_info *game);
void missile_render(struct citro_info *prog, struct game_info *game);
void missile_free(struct citro_info *prog, gameobject_t *self);

void spawn_bonus(struct game_info *game);
void bonus_logic(struct citro_info *prog, struct game_info *game);
void bonus_render(struct citro_info *prog, struct game_info *game);
void bonus_free(struct citro_info *prog, gameobject_t *self);

void bullshit_functino(struct game_info *game);
#endif
