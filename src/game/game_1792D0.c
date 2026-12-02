#include "types.h"

/*
 * Reviewed source unit: src/game/game_1792D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1514BE20
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);

typedef struct Game1792D0Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Game1792D0Vec3;

typedef struct Game1792D0Object {
    u8 pad0[0x34];
    Game1792D0Vec3 pos;
    Game1792D0Vec3 cur;
    u8 pad4C[0x15C - 0x4C];
    f32 factor;
} Game1792D0Object;

void func_1514BE20(void *arg0) {
    Game1792D0Vec3 target;
    Game1792D0Vec3 interp;
    Game1792D0Object *obj = arg0;
    Game1792D0Vec3 delta;

    target.x = obj->pos.x;
    target.y = obj->pos.y + 100.0f;
    target.z = obj->pos.z;
    interp.x = obj->cur.x + (target.x - obj->cur.x) * obj->factor;
    interp.y = obj->cur.y + (target.y - obj->cur.y) * obj->factor;
    interp.z = obj->cur.z + (target.z - obj->cur.z) * obj->factor;
    {
        f32 length;
        f32 unused;

        delta.x = interp.x - obj->pos.x;
        delta.y = interp.y - obj->pos.y;
        delta.z = interp.z - obj->pos.z;
        if (vec3Normalize(&delta.x, &delta.x, &length, &unused) != 0) {
            obj->cur.x = obj->pos.x + delta.x * 100.0f;
            obj->cur.y = obj->pos.y + delta.y * 100.0f;
            obj->cur.z = obj->pos.z + delta.z * 100.0f;
        } else {
            obj->cur = obj->pos;
        }
    }
}

