// func_15055E50 (src/game/game_83300.c): stage 5: full=34 text=30 reloc=4 shape=13 (G83Near, was 55/51); needs file decl widened to (u8 *, s32) and own literals 1e9f/0.1f (D_80099438/0x8009943C). New: zone = D_800D18B0 + i; post = zone->posts; if (sqrtf(distSq) - radius < best) { dist = sqrtf(distSq); ... best = dist - radius } removes the CSE of dist-radius (dist in f22); nearX/nearZ declared before best gives sp+0x40/0x3C; nearX = dx*inv*radius; nearX = px + nearX forms flip add.s operand order. Left: post is a copy (lw a1; move a2,a1) in the target but t0 here (post def and the D_800D18B0 candidate share block 18, so post cannot take a2), zone addr ring t0/a1 swap, addu operand order, flags sw after swc1 x. deadsweep sweep (+extra locals) finds nothing.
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
    f32 nearX;
    f32 nearZ;
    f32 best;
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
        zone = D_800D18B0 + i;
        post = zone->posts;
        count = zone->count;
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
                            dist = dx * inv * radius;
                            *(f32 *)(arg0 + 0x14) = px + dist;
                            *(s32 *)(arg0 + 0xF4) |= 0x2000;
                            *(f32 *)(arg0 + 0x1C) = post->z + dz * inv * radius;
                        }
                    } else {
                        found = 1;
                        distSq = dx * dx + dz * dz + 0.1f;
                        if (distSq < radius * radius) {
                            outside = 0;
                        } else {
                            if (sqrtf(distSq) - radius < best) {
                                dist = sqrtf(distSq);
                                inv = 1.0f / dist;
                                best = dist - radius;
                                nearX = dx * inv * radius;
                                nearX = px + nearX;
                                nearZ = dz * inv * radius;
                                nearZ = pz + nearZ;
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
