// func_15055E50 (src/game/game_83300.c): stage 5: full=55 text=51 reloc=4 shape=17; unblocked (uninitialized nearX/nearZ at sp+0x40/0x3C tagged ORIG). Keys: arg1 is s32 (no andi), 1e9f/0.1f are own literals (hoisted to fs5/fs3; externs are not hoisted), zone declared last keeps frame 0x58. Left: post pointer is a copy of zone->posts (lw a1; move a2,a1) and the target keeps dist in f22 and recomputes dist - radius; &zone->posts[i] form scored 71.
/* needs: the file declaration `void func_15055E50(u8 *, u8);` widened to (u8 *, s32) (raw uses a1 unmasked; func_15059140 stays 0);
 * literals 1e9f/0.1f are this function's own pool at 0x80099438 (needs a game_83300 layout entry (0, 0x8) ahead of the existing pools). */
typedef struct Game83300ZonePost {
    s16 x;
    s16 z;
    s16 y;
    s16 height;
    u16 radius;
} Game83300ZonePost;

typedef struct Game83300Zone {
    Game83300ZonePost *posts;
    u16 count;
    u16 id;
} Game83300Zone;

extern Game83300Zone *D_800D18B0;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15055E50(u8 *arg0, s32 arg1) {
    Game83300ZonePost *post;
    s32 i;
    s32 count;
    s32 outside;
    s32 found;
    f32 best;
    f32 nearX;
    f32 nearZ;
    f32 px;
    f32 pz;
    f32 radius;
    f32 dx;
    f32 dz;
    f32 distSq;
    f32 dist;
    f32 inv;
    Game83300Zone *zone;

    outside = 1;
    found = 0;
    if (arg0[4] == 0x3A) {
        if (*(f32 *)(arg0 + 0x14) > 1200.0f) {
            *(f32 *)(arg0 + 0x14) = 1200.0f;
        }
        if (*(f32 *)(arg0 + 0x14) < -1200.0f) {
            *(f32 *)(arg0 + 0x14) = -1200.0f;
        }
        if (*(f32 *)(arg0 + 0x1C) > 1200.0f) {
            *(f32 *)(arg0 + 0x1C) = 1200.0f;
        }
        if (*(f32 *)(arg0 + 0x1C) < -1200.0f) {
            *(f32 *)(arg0 + 0x1C) = -1200.0f;
        }
    }
    if (arg1 != 0 && D_800D18B0 != NULL && arg0[0x13D] < 100) {
        best = 1000000000.0f;
        for (i = 0; arg1 != D_800D18B0[i].id; i++) {
            if (D_800D18B0[i].posts == NULL) {
                return;
            }
        }
        zone = &D_800D18B0[i];
        count = zone->count;
        post = zone->posts;
        for (i = 0; i < count; i++, post++) {
            if (outside || (post->radius & 0x8000)) {
                if (post->y <= *(f32 *)(arg0 + 0x18) && *(f32 *)(arg0 + 0x18) <= post->y + post->height) {
                    px = post->x;
                    pz = post->z;
                    radius = post->radius & 0x7FFF;
                    dx = *(f32 *)(arg0 + 0x14) - px;
                    dz = *(f32 *)(arg0 + 0x1C) - pz;
                    if (post->radius & 0x8000) {
                        distSq = dx * dx + dz * dz + 0.1f;
                        if (distSq < radius * radius) {
                            inv = 1.0f / sqrtf(distSq);
                            *(f32 *)(arg0 + 0x14) = px + dx * inv * radius;
                            *(s32 *)(arg0 + 0xF4) |= 0x2000;
                            *(f32 *)(arg0 + 0x1C) = post->z + dz * inv * radius;
                        }
                    } else {
                        found = 1;
                        distSq = dx * dx + dz * dz + 0.1f;
                        if (distSq < radius * radius) {
                            outside = 0;
                        } else {
                            dist = sqrtf(distSq);
                            if (dist - radius < best) {
                                inv = 1.0f / dist;
                                best = dist - radius;
                                nearX = px + dx * inv * radius;
                                nearZ = pz + dz * inv * radius;
                            }
                        }
                    }
                }
            }
        }
        if (outside && found) {
            *(f32 *)(arg0 + 0x14) = nearX; // ORIG: reads uninitialized stack at 0x15056110
            *(s32 *)(arg0 + 0xF4) |= 0x2000;
            *(f32 *)(arg0 + 0x1C) = nearZ; // ORIG: reads uninitialized stack at 0x1505611C
        }
    }
}
