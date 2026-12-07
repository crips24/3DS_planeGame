#include "c2d/sprite.h"
#include "hunter.h"

rect_t get_rekt (C2D_Sprite sprite)
{
    rect_t areturn;
    areturn.pos_x = sprite.params.pos.x;
    areturn.pos_y = sprite.params.pos.y;
    areturn.height = sprite.params.pos.h;
    areturn.width = sprite.params.pos.w;

    return areturn;
}

int rect_intersect_check(rect_t rect1, rect_t rect2)
{
        return rect1.pos_x < rect2.pos_x + rect2.width && rect1.pos_x + rect1.width > rect2.pos_x
        && rect1.pos_y < rect2.pos_y + rect2.height && rect1.pos_y + rect1.height > rect2.pos_y;
}