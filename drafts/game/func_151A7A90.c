// func_151A7A90 (src/game/game_1D4E00.c): stage 1: score=none; not attempted this unit (budget). Old CONKER candidate as stored in the #if 0 block: it redeclares effectNodeDestroy(s32) against game_functions.h's void * prototype (cfe error); call it with arg0 and drop that line. Target keeps two flags in t0/t1 across the callback jalr calls (spilled to 0x64/0x63).
typedef struct {
    u8 pad0[0x64];
    f32 (*points)[6];
} Game1D4E00Curve;

f32 randomUnitFloat(void);
void func_151A8340(Game1D4E00Curve *, s16, s16, f32, s16);
void vec3Cross(void *, void *, void *);
extern s32 (*D_8008F940[])(Game1D4E00Curve *);
extern s32 (*D_8008F948[])(Game1D4E00Curve *);
extern f32 frameDelta;
extern s32 frameTicks;

void effectNodeDestroy(s32);
void func_151A7A90(Game1D4E00Curve *arg0) {
    Game1D4E00Curve *countOwner;
    struct { u8 expired; } state;
    Vec3f cross;
    Vec3f axis;
    Vec3f delta;
    f32 (*point)[6];
    f32 x, y, z;
    s32 callbackIndex;

    countOwner = arg0;
    state.expired = 0;
    if (arg0->pad0[0x1C] & 1) {
        *(s16 *)((u8 *)arg0 + 0x10) -= frameTicks;
        if (*(s16 *)((u8 *)arg0 + 0x10) < 0) {
            state.expired = 1;
        }
    }
    callbackIndex = *(s8 *)((u8 *)arg0 + 0x2C);
    if (callbackIndex != -1 && state.expired == 0) {
        state.expired = D_8008F940[callbackIndex](arg0) == 0;
    }
    callbackIndex = *(s8 *)((u8 *)arg0 + 0x2D);
    if (callbackIndex != -1 && state.expired == 0) {
        state.expired = D_8008F948[callbackIndex](arg0) == 0;
    }
    if (state.expired == 0) {
        *(f32 *)((u8 *)arg0 + 0x68) -= frameDelta;
        if (*(f32 *)((u8 *)arg0 + 0x68) < 0.0f) {
            func_151A8340(arg0, 0, (s16)(*(s16 *)((u8 *)arg0 + 0x12) - 1),
                          *(f32 *)((u8 *)arg0 + 0x20), 100);
            *(f32 *)((u8 *)arg0 + 0x68) = randomUnitFloat() * *(f32 *)((u8 *)arg0 + 0x18) + *(f32 *)((u8 *)arg0 + 0x14);
        }
        if (arg0->pad0[0x1C] & 2) {
            delta.x = *(f32 *)((u8 *)arg0 + 0x3C) - *(f32 *)((u8 *)arg0 + 0x30);
            delta.y = *(f32 *)((u8 *)arg0 + 0x40) - *(f32 *)((u8 *)arg0 + 0x34);
            delta.z = *(f32 *)((u8 *)arg0 + 0x44) - *(f32 *)((u8 *)arg0 + 0x38);
            axis = *(Vec3f *)((u8 *)arg0 + 0x48);
            vec3Cross(&delta, &axis, &cross);
            cross.x *= *(f32 *)((u8 *)arg0 + 0x58);
            cross.y *= *(f32 *)((u8 *)arg0 + 0x58);
            cross.z *= *(f32 *)((u8 *)arg0 + 0x58);
            callbackIndex = 0;
            point = arg0->points;
            if (*(s16 *)((u8 *)arg0 + 0x12) > 0) {
                do {
                    x = (*point)[0];
                    y = (*point)[1];
                    z = (*point)[2];
                    callbackIndex++;
                    point++;
                    point[-1][3] = *(f32 *)((u8 *)arg0 + 0x30) + x * cross.x + y * axis.x + z * delta.x;
                    point[-1][4] = *(f32 *)((u8 *)arg0 + 0x34) + x * cross.y + y * axis.y + z * delta.y;
                    point[-1][5] = *(f32 *)((u8 *)arg0 + 0x38) + x * cross.z + y * axis.z + z * delta.z;
                } while (callbackIndex < *(s16 *)((u8 *)countOwner + 0x12));
            }
        }
    }
    if (state.expired != 0) {
        effectNodeDestroy((s32)arg0);
    }
}
