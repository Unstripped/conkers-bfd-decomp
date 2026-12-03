// func_15086098 (src/game/game_B3020.c): stage 6: full=4 text=4 reloc=0 shape=0; D8AI: 19->4. Needs struct GameB3020Point pad7[7] -> pad7,radius,links[5] (file-local) and LEVER s32 func_15086C70(s32) (B4080 definition returns func_150A3194's value). DERIVED: (1) target ex/ez reuse dx/dz (ex lands in dx's f2, ez in dz's f12): write dx = x - (px + dx*t); dz = ...; dist = dx*dx + dz*dz; (2) add.s px-first needs a non-leaf px at cfe (Q2090): (f32)px casts (2 FAKEs; s16/s32 px locals make px non-leaf but drop the f32 px/pz callee-saved pressure: 1.0f hoisted into f30, x/z shift, 116+); (3) px/pz f32 vars must stay (their colours f22/f24 are the target's saved-but-unused f22): without them 1.0f is hoisted (b1: 45). (4) permuter hint t = -(...); inv = t; puts the plane term in f16 before the cvt candidates (bit order on an adjsave-30 tie: neg holder bit 107 < cvt x 109), giving cvt x f18 / cvt z f20 as in the target. Remaining: final t f16 vs target f24: target keeps the neg holder (f16, adjsave>=30, bit<109) and t (low priority, coloured after the f22 var) as two variables; every split tried (radius/limit/dist/ex as holder, dist as t) collapses x/z params (68+).
typedef struct GameB3020Point {
    s16 x;
    s16 y;
    s16 z;
    u8 group;
    u8 pad7;
    u8 radius;
    u8 links[5];
    u8 room;
    u8 padF;
} GameB3020Point;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_15085DF8(f32, f32, f32, s8, s8);
u8 func_15085DA8(f32);
extern u8 *pathNodes;
s32 func_150A32B4(s32, s32, s32, s32);
s32 func_15086C70(s32);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);
extern f32 D_8009D9D0;

s32 func_15086098(f32 x, f32 y, f32 z, s8 room, s8 group, u8 *arg5, u8 *arg6) {
    GameB3020Point *cursor;
    s32 next;
    s32 found;
    s32 result;
    s32 link;
    s32 best;
    s32 i;
    f32 limit;
    f32 radius;
    f32 bestDist;
    f32 dx;
    f32 dz;
    f32 px;
    f32 pz;
    f32 inv;
    f32 t;
    f32 ex;
    f32 ez;
    f32 dist;

    result = 0xFF;
    found = func_15085DF8(x, y, z, 0, func_15085DA8(y));
    if (room > 0 && found != 0xFF) {
        link = func_15086C70(found);
        if (link != 0 && func_150A32B4(link, (s32)x, (s32)y, (s32)z) != 0) {
            result = func_15086364(found, room, group, arg5, arg6);
        } else {
            limit = D_8009D9D0;
            radius = 2.0f * ((GameB3020Point *)(pathNodes + (found << 4)))->radius;
            if (limit < radius * radius) {
                result = func_15086364(found, room, group, arg5, arg6);
            } else {
                best = 0xFF;
                bestDist = limit;
                i = 0;
                cursor = (GameB3020Point *)(pathNodes + (found << 4));
                do {
                    next = cursor->links[0];
                    i++;
                    if (next != 0xFF) {
                        dx = ((GameB3020Point *)pathNodes + next)->x - ((GameB3020Point *)(pathNodes + (found << 4)))->x;
                        dz = ((GameB3020Point *)pathNodes + next)->z - ((GameB3020Point *)(pathNodes + (found << 4)))->z;
                        inv = 1.0f / sqrtf(dx * dx + dz * dz);
                        dx *= inv;
                        dz *= inv;
                        t = -(((GameB3020Point *)(pathNodes + (found << 4)))->x * dx + ((GameB3020Point *)(pathNodes + (found << 4)))->z * dz);
                        inv = t;
                        px = ((GameB3020Point *)(pathNodes + (found << 4)))->x;
                        pz = ((GameB3020Point *)(pathNodes + (found << 4)))->z;
                        t = x * dx + z * dz + inv;
                        if (t > 0.0f) {
                            dx = x - ((f32)px + dx * t); // FAKE: (f32) on an f32 makes px a non-leaf so add.s takes px first (Q2090)
                            dz = z - ((f32)pz + dz * t); // FAKE: (f32) keeps pz first in add.s (Q2090)
                            dist = dx * dx + dz * dz;
                            if (dist < bestDist) {
                                best = next;
                                bestDist = dist;
                            }
                        }
                    }
                    cursor = (GameB3020Point *)((u8 *)cursor + 1);
                } while (i < 5);
                if (best != 0xFF) {
                    i = func_15086364(found, room, group, arg5, arg6);
                    if (i == best) {
                        result = i;
                    }
                }
            }
        }
    }
    if (result != 0xFF) {
        found = result;
    }
    return found;
}
