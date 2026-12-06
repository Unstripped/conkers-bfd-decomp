#include "types.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_1F1F60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

void func_151C4AB0(u8 *effect, u8 *message, u8 messageType) {
    s32 from;
    u8 *state;

    state = effect + 0x110;
    if (messageType == 0x2D) {
        from = *(s32 *)message;
        if (from == *(s32 *)(state + 0x90)) {
            *(s32 *)(state + 0x90) = *(s32 *)(message + 4);
            state[0x94] = message[9];
            return;
        }
        if (*(s32 *)(message + 4) == *(s32 *)(state + 0x90)) {
            *(s32 *)(state + 0x90) = from;
            state[0x94] = message[8];
        }
    }
}
typedef struct Game1F1F60Hit {
    void *actor;
    f32 dist;
    Vec3f hit;
    Vec3f normal;
    Vec3f point;
    Vec3f start;
    Vec3f end;
    s16 surface[9];
    s16 field_56;
    s8 field_58;
    u8 type;
    s8 field_5A;
    u8 pad5B;
    u8 *field_5C;
    s32 field_60;
} Game1F1F60Hit;

void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void func_151C2050(void *, Vec3f *, Vec3f *, s32, f32);
extern u8 *placedObjects;

s32 func_151C4B0C(Game1F1F60Hit *cachedHit, Game1F1F60Hit *result, Vec3f *origin, Vec3f *target, f32 *distanceOut, f32 distanceScale,
                  u8 castEnabled, Vec3f *altOrigin, Vec3f *altTarget, u8 *flags, u8 flagMask, f32 missDistance, void *arg12, s8 arg13,
                  u8 arg14, u8 arg15, s32 arg16, u8 arg17) {
    Game1F1F60Hit hit;

    if (cachedHit != NULL) {
        *result = *cachedHit;
        if (origin->x != result->start.x || origin->y != result->start.y || origin->z != result->start.z) {
            result->end.x = result->hit.x - origin->x;
            result->end.y = result->hit.y - origin->y;
            result->end.z = result->hit.z - origin->z;
            result->start = *origin;
            if (vec3Normalize(&result->end.x, &result->end.x, &result->dist, NULL) == 0) {
                return 0;
            }
        }
        if (arg17 != 0 && (result->type == 2 || result->type == 3)) {
            func_15081690(arg12, result->start.x, result->start.y, result->start.z, result->end.x, result->end.y,
                          result->end.z, &hit, 0.0f, 0, 1, 1, -1, 0, arg16);
            if (hit.type != 0) {
                *result = hit;
            }
        }
        *distanceOut = result->dist * distanceScale;
    } else if (castEnabled != 0) {
        u8 found;
        s32 index;

        index = -1;
        if (altOrigin != NULL && altTarget != NULL) {
            result->start = *altOrigin;
            result->end = *altTarget;
        } else {
            result->start = *origin;
            result->end = *target;
        }
        func_15081690(arg12, result->start.x, result->start.y, result->start.z, result->end.x, result->end.y,
                      result->end.z, result, 0.0f, 0, arg14 ? 0 : 1, (arg15 != 0 && arg14 != 0) ? 0 : 1, arg13,
                      0, arg16);
        if (result->field_5C == NULL) {
            index = -1;
        } else {
            index = (result->field_5C - placedObjects) / 160;
        }
        if (result->type == 0) {
            found = 0;
        } else if (result->type == 1) {
            found = 1;
        } else if (altOrigin != NULL && altTarget != NULL) {
            f32 dist;
            Game1F1F60Hit saved;

            saved = *result;
            result->start = *origin;
            result->end.x = result->hit.x - origin->x;
            result->end.y = result->hit.y - origin->y;
            result->end.z = result->hit.z - origin->z;
            if (vec3Normalize(&result->end.x, &result->end.x, &result->dist, NULL) == 0) {
                return 0;
            }
            dist = result->dist;
            found = func_150AC9C0(result->hit.x, result->hit.y, result->hit.z, result->end.x, result->end.y, result->end.z,
                                  NULL, result->surface, &result->hit.x, &result->hit.y, &result->hit.z, &result->dist,
                                  &index, &result->field_60, 0.0f);
            if (found) {
                result->dist += dist;
                result->start = *origin;
            }
        } else {
            found = func_150AC9C0(origin->x, origin->y, origin->z, result->end.x, result->end.y, result->end.z, NULL,
                                  result->surface, &result->hit.x, &result->hit.y, &result->hit.z, &result->dist, &index,
                                  &result->field_60, 0.0f);
        }
        if (found) {
            *distanceOut = result->dist * distanceScale;
            if (origin->x != result->start.x || origin->y != result->start.y || origin->z != result->start.z) {
                result->end.x = result->hit.x - origin->x;
                result->end.y = result->hit.y - origin->y;
                result->end.z = result->hit.z - origin->z;
                result->start = *origin;
                if (vec3Normalize(&result->end.x, &result->end.x, &result->dist, NULL) == 0) {
                    return 0;
                }
            }
            func_151C2050(arg12, &result->hit, &result->end, result->field_60, result->dist);
            if (index == -1) {
                result->field_5C = NULL;
            } else {
                result->field_5C = placedObjects + index * 160;
            }
        } else {
            *flags &= ~flagMask;
            *distanceOut = missDistance;
            if (target == NULL && altTarget == NULL) {
                return 0;
            }
        }
    } else {
        *flags &= ~flagMask;
        *distanceOut = missDistance;
        result->start = *origin;
        if (target != NULL) {
            result->end = *target;
        } else if (altTarget != NULL) {
            result->end = *altTarget;
        } else {
            return 0;
        }
    }
    return 1;
}
