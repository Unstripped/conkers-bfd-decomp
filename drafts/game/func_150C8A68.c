// func_150C8A68 (src/game/game_F5D80.c): stage 3: full=60 text=52 reloc=7 shape=26, 237 vs 236 lines (D8BT, base 074e617b; started from the CONKER candidate, cameras[].unk380 -> viewYawDegrees). Frame 0x98 and homes right with 10 named words: heading(#1), expired u8 (#2 -> 0x93), oldRadius 0x8C, cosine, sine, bias, position[3] at 0x74, angle; 0.71111113f/10894295.0f as literals (D_800A0534/D_800A0530 ROM words 0x3F360B61/0x4B263BD7). Still FAKE volatile expired (without it uopt colours expired v0 and adds a spill temp: frame 0xA0). Target loads the two constants with separate luis (as1 shares one for TU literals: sign they are locals from externs, then two more named words -> frame needs 2 fewer). Left: &frameDelta a0 vs v1, angle/heading temps (target a0 reused for angle-0x40), position[0]/[2] reload order, bc1fl delay slots.
typedef struct GameF5D80RadialEffect {
    u8 pad0[0x10];
    f32 x, y, z;
    u8 flags;
    s8 checkCallback;
    u8 pad1E[2];
    f32 speed;
    u8 pad24[4];
    s16 remaining, growUntil;
    f32 growRate;
    s16 shrinkFrom;
    u8 pad32[2];
    f32 shrinkRate, emissionRate;
    s8 emitCallback, updateCallback;
    u8 pad3E[2];
    f32 size, radius, spacing;
    s16 duration;
    u8 pad4E[2];
    f32 pending;
} GameF5D80RadialEffect;

extern f32 frameDelta;
extern s32 frameTicks;
extern s32 renderPlayerIndex;
extern f32 D_800A052C, D_800A0530, D_800A0534;
extern void (*D_80088858[])(void *, f32 *, s32, f32, f32);
extern s32 (*D_80088860[])(void *);
extern void (*D_80088864[])(void *, f32);

void func_150C8A68(GameF5D80RadialEffect *arg0) {
    s32 heading;
    volatile u8 expired;
    f32 oldRadius;
    f32 cosine;
    f32 sine;
    s32 bias;
    f32 position[3];
    s32 angle;

    expired = 0;
    if (arg0->flags & 1) {
        arg0->remaining -= frameTicks;
        if (arg0->remaining < 0) {
            expired = 1;
        }
    }
    if (expired == 0) {
        oldRadius = arg0->radius;
        angle = arg0->remaining;
        arg0->radius += arg0->speed * frameDelta;
        if (arg0->growUntil < angle) {
            arg0->size = (s16)(arg0->duration - angle) * arg0->growRate;
        }
        if (angle < arg0->shrinkFrom) {
            arg0->size = angle * arg0->shrinkRate;
        }
        if (arg0->emitCallback != -1) {
            arg0->pending += arg0->emissionRate * frameDelta * (D_800A052C * arg0->radius);
            if (arg0->pending > 1.0f) {
                do {
                    bias = (s32)(cameras[renderPlayerIndex].viewYawDegrees * 0.71111113f);
                    angle = (randomU32() % 81U + bias) - 0x28;
                    heading = angle & 0xFF;
                    cosine = byteAngleSin((angle - 0x40) & 0xFF);
                    sine = byteAngleSin(heading);
                    position[0] = arg0->x + cosine * arg0->radius;
                    position[1] = arg0->y;
                    position[2] = arg0->z + sine * arg0->radius;
                    if (position[0] * position[0] + position[2] * position[2] < 10894295.0f) {
                        D_80088858[arg0->emitCallback](arg0, position, heading & 0xFF, cosine, sine);
                    }
                    arg0->pending -= 1.0f;
                } while (arg0->pending > 1.0f);
            }
        }
        if (arg0->updateCallback != -1) {
            D_80088864[arg0->updateCallback](arg0, oldRadius);
        }
        if ((arg0->checkCallback != -1) && (D_80088860[arg0->checkCallback](arg0) == 0)) {
            expired = 1;
        }
    }
    if (expired != 0) {
        effectNodeDestroy(arg0);
    }
}
