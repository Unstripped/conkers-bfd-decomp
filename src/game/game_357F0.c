#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_357F0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15008340
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game357F0Region {
    s16 x, y, z;
    s16 radiusX, radiusY, radiusZ;
    u8 pad0C[4];
    f32 angle;
    u8 byte14, flags;
} Game357F0Region;
f32 func_15047C00(f32);
f32 func_15047D60(f32);
u32 func_10024770(void);
extern f32 D_80095B10, D_80095B14, D_80095B18, D_80095B1C, D_80095B20;
extern f32 D_80095B24, D_80095B28, D_80095B2C, D_80095B30;

void func_15008340(Game357F0Region *region, f32 *outX, f32 *outZ, f32 *outTop, f32 *outBottom) {
    switch (region->flags & 3) {
    default:
        *outX = (f32) region->x;
        *outZ = (f32) region->z;
        *outTop = (f32) region->y + (f32) region->radiusY;
        *outBottom = (f32) region->y - (f32) region->radiusY;
        break;
    case 2: {
        f32 angle;
        f32 sine;
        f32 cosine;
        f32 offsetX;
        f32 offsetZ;

        angle = region->angle * D_80095B10;
        sine = func_15047D60(angle);
        cosine = func_15047C00(angle);
        offsetX = (f32) ((func_10024770() * randomU32()) & 0xFFFF) * D_80095B14 * (2.0f * region->radiusX) +
                  (f32) -region->radiusX;
        offsetZ = (f32) ((func_10024770() * randomU32()) & 0xFFFF) * D_80095B18 * (2.0f * region->radiusZ) +
                  (f32) -region->radiusZ;
        *outX = (f32) region->x + (offsetX * cosine + offsetZ * sine);
        *outZ = (f32) region->z + (offsetZ * cosine - offsetX * sine);
        *outTop = (f32) region->y + (f32) region->radiusY;
        *outBottom = (f32) region->y;
    }
        break;
    case 0: {
        f32 angle;
        f32 sine;
        f32 cosine;
        f32 distance;

        angle = sine = (f32) ((func_10024770() * randomU32()) & 0xFFFF) * D_80095B1C * 2.0f * D_80095B20; // FAKE: dead store to sine keeps angle out of a register after the first call (sine stored before the angle reload)
        sine = func_15047D60(angle);
        cosine = func_15047C00(angle);
        distance = (f32) ((func_10024770() * randomU32()) & 0xFFFF) * D_80095B24 * region->radiusX;
        *outX = (f32) region->x + distance * cosine;
        *outZ = (f32) region->z - distance * sine;
        *outTop = (f32) region->y + (f32) region->radiusY;
        *outBottom = (f32) region->y;
    }
        break;
    case 1: {
        f32 angle;
        f32 sine;
        f32 cosine;
        f32 distance;

        angle = sine = (f32) ((func_10024770() * randomU32()) & 0xFFFF) * D_80095B28 * 2.0f * D_80095B2C; // FAKE: dead store to sine keeps angle out of a register after the first call (sine stored before the angle reload)
        sine = func_15047D60(angle);
        cosine = func_15047C00(angle);
        distance = (f32) ((func_10024770() * randomU32()) & 0xFFFF) * D_80095B30 * region->radiusX;
        *outX = (f32) region->x + distance * cosine;
        *outZ = (f32) region->z - distance * sine;
        *outTop = (f32) region->y + (f32) region->radiusX;
        *outBottom = (f32) region->y - (f32) region->radiusX;
    }
        break;
    }
}
