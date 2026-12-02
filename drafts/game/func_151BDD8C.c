// func_151BDD8C (src/game/game_1E9A30.c): stage 6: full=150 text=139 reloc=2 shape=6; typed BurstNode rewrite, frame 0xA8 and every stack row match, else-loop separate u8 counter j, effect pointers via data->sparks[i]+0x110 (unfolded like target). Remaining: transform-loop 'object' (adjsave 70) is coloured v0 first; target has object=a2, 12=a3, -5=t2, data=t3, owner=t4 with v0 unused in that loop (v0 forbidden/lower priority there). Permuter (600s) only reached 400 with a semantics-breaking object[j] index. Tried matrices local (worse), direct data->sparks[i] reads (reloads), loop-bound variable (490, outer regs only).
void matrixTransformOffsets(s32 *, s32 *, s32, s32);
extern Vec3i D_800AA778, D_800AA784, D_800AA790, D_800AA79C;
extern u16 **playerPadTable;
extern u8 actors[];

typedef struct { u8 pad0[0x48]; f32 width, height; u8 pad50[8]; u8 flags; } Game1E9A30TrailEffect;
typedef struct { u8 pad0[4]; f32 scale; } Game1E9A30SparkEffect;

void func_151BDD8C(Game1E9A30BurstNode *node) {
    u8 i;
    u8 j;
    Game1E9A30Actor *owner;
    Vec3i starts[2];
    Vec3i ends[2];
    s32 player;
    Vec3i *inputs[4];
    Vec3i *outputs[4];
    Game1E9A30BurstData *data;
    u8 *object;
    Game1E9A30TrailEffect *trail;
    Game1E9A30SparkEffect *spark;
    s32 pad[4];

    owner = node->data.owner;
    data = &node->data;
    if ((owner->alive == 0) || (owner->id != data->id)) {
        *(s16 *)((u8 *)node + 0xE) = -1;
        return;
    }
    if ((*(s32 *)((u8 *)owner + 0x1D4) != 0) && ((((u8 *)owner)[0x74] & 0xF) != 0xF)) {
        inputs[0] = &D_800AA778;
        inputs[1] = &D_800AA784;
        inputs[2] = &D_800AA790;
        inputs[3] = &D_800AA79C;
        outputs[0] = &starts[0];
        outputs[1] = &starts[1];
        outputs[2] = &ends[0];
        outputs[3] = &ends[1];
        matrixTransformOffsets((s32 *)inputs, (s32 *)outputs, *(s32 *)((u8 *)owner + 0x1D4) + 0x40, 4);
        for (i = 0; i < 2; i++) {
            object = data->sparks[i];
            if (object != NULL) {
                object[0x168] |= 1;
                *(Vec3i *)(object + 0x34) = starts[i];
                *(Vec3i *)(object + 0x40) = ends[i];
            }
            object = data->glows[i];
            if (object != NULL) {
                *(s32 *)(object + 0x58) |= 2;
                *(s32 *)(object + 0x58) &= ~4;
                *(Vec3i *)(object + 0x34) = starts[i];
                *(Vec3i *)(object + 0x40) = ends[i];
            }
        }
    } else {
        for (j = 0; j < 2; j++) {
            if (data->sparks[j] != NULL) {
                trail = (Game1E9A30TrailEffect *)((u8 *)data->sparks[j] + 0x110);
                trail->flags &= ~1;
            }
            if (data->glows[j] != NULL) {
                *(s32 *)((u8 *)data->glows[j] + 0x58) &= ~2;
            }
        }
    }
    player = (s32)((u8 *)owner - actors) / 812;
    if (player < 4) {
        for (i = 0; i < 2; i++) {
            if (data->sparks[i] != NULL) {
                trail = (Game1E9A30TrailEffect *)((u8 *)data->sparks[i] + 0x110);
                if (*playerPadTable[(u8)player] & 0x8000) {
                    trail->width = 6.0f;
                    trail->height = 21.0f;
                } else {
                    trail->width = 3.0f;
                    trail->height = 8.0f;
                }
            }
            if (data->glows[i] != NULL) {
                spark = (Game1E9A30SparkEffect *)((u8 *)data->glows[i] + 0x170);
                if (*playerPadTable[(u8)player] & 0x8000) {
                    spark->scale = 1.5f;
                } else {
                    spark->scale = 1.0f;
                }
            }
        }
    }
}
