// func_1509093C (src/game/game_BC510.c): stage 3: full=192 text=169 reloc=12 shape=94 (D9D, base 4f79cba1; was 232; 626 vs 625 insns, frame 152 vs 160). LEVERS (unchanged, apply first): 'void func_1509093C(void);' above hudUpdate; literals 0.02f/3.2f/0.2f/0.2f/0.6f/0.2f = own .rodata D_8009DD28..DD3C. Rule derived: the target computes all six colour factors before the loop (negu at + shift chains, kept in v0/a1/a2/a3/t2/t3); our draft's redB/greenB/blueB are copy-propagated into the loop's else-arm (uopt find_replacements) and recomputed there with -97/-94/-91 coloured as constants (multu). A kill of the leaf between the definitions and the loop stops it: fade folded into i (this draft: the for-init i = 0 kills it) or a dead 'fade = 0;' before the loop (195) both give the target's pre-loop block. BUT the target's colour-loop i = 0 is PRE-placed on the blend-loop exit (0x1d5c), so in the original fade != i and the real blocker is still unknown; it also keeps blueA = 255 a separate non-propagated variable (li a2,255 at 0x1d74) while value*255 (sll/subu) and fade = 255 (li v1) use their own constants (ours shares one coloured 255: multu/move). The base draft's frame 160 came from the propagated expressions' temploc words; without them the frame is 152, so the target's 2 bottom temp words have another source. Tried without effect: colour vars u8 (263)/s16 (268)/all u8 (312), block-scoped colour vars (232), defs moved into the loop top (232), blueA assigned before the resource chain (192), ticks*fieldAC operand swap (192, cfe puts the field load left). Remaining D5F2 items untouched: resource-chain loads in v0 (a cross-block variable in the target), copy-loop IV a0 vs v0 (Q1996), level in ra, 0.0f placement, FPR temps.
typedef struct D5F2Vtx {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} D5F2Vtx;

typedef struct D5F2Point {
    s16 x, y, z;
    u8 r, g, b, a;
} D5F2Point;

typedef struct D5F2DisplayState {
    u8 matrices[0x80];
    s32 displayList;
    D5F2Vtx *buffers[2];
    D5F2Point *points[2];
    f32 blend;
    f32 blendStep;
    f32 blendLimit;
    f32 fieldA0;
    f32 fieldA4;
    f32 fieldA8;
    f32 fieldAC;
    u16 resources[4];
    s16 timer;
    u8 alpha;
    u8 count;
} D5F2DisplayState;

extern u8 D_800D24C8[];
extern u16 D_800CC382;
extern u16 D_8009025A, D_80090262, D_80090266, D_8009026E, D_80090272;
void func_10023A10(void *, void *, s32);
s32 func_1502FE10(s32, void *, void *, void **, void *, s32, s32);
s32 func_1502B7F0(s32 *, s32, ...);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

#define D5F2_STATE ((D5F2DisplayState *)D_800D24C8)

void func_1509093C(void) {
    f32 limit;
    D5F2Point *base;
    D5F2Point *target;
    s32 i;
    D5F2Vtx *buffer;
    f32 blend;
    s32 value;
    s32 level;
    f32 ticks;
    s32 *lists;
    u8 count;
    D5F2Vtx *data;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 redA;
    s32 greenA;
    s32 blueA;
    s32 redB;
    s32 greenB;
    s32 blueB;
    f32 step;
    s32 timer;
    u32 time;

    if (actors[0xAD] != 0) {
        value = *(u16 *)(actors + 0xB2);
    } else {
        value = 0;
    }
    if (value >= 0x5B) {
        if (D5F2_STATE->alpha == 0) {
            D5F2_STATE->alpha = 0xFF;
            D5F2_STATE->blend = 0;
            D5F2_STATE->fieldA0 = 0.0f;
            D5F2_STATE->blendStep = 0.02f;
            D5F2_STATE->fieldA8 = 0.0f;
            D5F2_STATE->fieldAC = 0.0f;
            D5F2_STATE->fieldA4 = 3.2f;
            D5F2_STATE->timer = (randomU32() & 0x3F) + 0x3C;
        }
        time = D_800CC382;
    } else {
        D5F2_STATE->alpha = 0;
        return;
    }
    D5F2_STATE->blendLimit = time / 720.0f;
    if (D5F2_STATE->blendLimit > 1.0f) {
        D5F2_STATE->blendLimit = 1.0f;
    }
    if (value < 0x5A1) {
        D5F2_STATE->blend += D5F2_STATE->blendStep * frameTicks;
        limit = D5F2_STATE->blendLimit - 0.2f;
        if (limit < 0.0f) {
            limit = 0.0f;
        }
        if (D5F2_STATE->blend <= limit) {
            D5F2_STATE->blendStep = -D5F2_STATE->blendStep;
            D5F2_STATE->blend = 2.0f * limit - D5F2_STATE->blend;
        } else {
            limit = D5F2_STATE->blendLimit + 0.2f;
            if (limit > 1.0f) {
                limit = 1.0f;
            }
            if (limit <= D5F2_STATE->blend) {
                D5F2_STATE->blendStep = -D5F2_STATE->blendStep;
                D5F2_STATE->blend = 2.0f * limit - D5F2_STATE->blend;
            }
        }
    }
    if (D5F2_STATE->displayList == 0) {
        func_1502FE10(0xB9, &lists, &count, (void **)&data, &sp68, (s32)&sp64, (s32)&sp60);
        D5F2_STATE->displayList = *lists;
        D5F2_STATE->count = ((u32)lists - (u32)data) >> 4;
        D5F2_STATE->buffers[0] = data;
        buffer = func_10003C40(D5F2_STATE->count * 16, 1, 2, 0);
        D5F2_STATE->buffers[1] = buffer;
        func_10023A10(data, buffer, D5F2_STATE->count * 16);
        base = func_10003C40(D5F2_STATE->count * 10, 1, 0, 0);
        D5F2_STATE->points[0] = base;
        for (i = 0; i < D5F2_STATE->count; i++) {
            base[i].x = data[i].x;
            base[i].y = data[i].y;
            base[i].z = data[i].z;
            base[i].r = data[i].r;
            base[i].g = data[i].g;
            base[i].b = data[i].b;
            base[i].a = data[i].a;
        }
        for (i = 1; i < 2; i++) {
            func_1502B7F0((s32 *)&D5F2_STATE->points[i], 2, 0x18, i - 1);
        }
    }
    base = D5F2_STATE->points[0];
    buffer = D5F2_STATE->buffers[drawBufferIndex];
    target = D5F2_STATE->points[1];
    blend = D5F2_STATE->blend;
    for (i = 0; i < D5F2_STATE->count; i++) {
        buffer[i].x = (f32)base[i].x + ((f32)target[i].x - (f32)base[i].x) * blend;
        buffer[i].y = (f32)base[i].y + ((f32)target[i].y - (f32)base[i].y) * blend;
        buffer[i].z = (f32)base[i].z + ((f32)target[i].z - (f32)base[i].z) * blend;
    }
    if (value < 0x1E0) {
        D5F2_STATE->resources[2] = D5F2_STATE->resources[3] = D_8009026E;
        D5F2_STATE->resources[0] = D5F2_STATE->resources[1] = D_8009025A;
    } else if (value < 0x3C0) {
        D5F2_STATE->resources[2] = D5F2_STATE->resources[3] = D_80090272;
        D5F2_STATE->resources[0] = D5F2_STATE->resources[1] = D_8009025A;
    } else if (value < 0x4B0) {
        D5F2_STATE->resources[2] = D5F2_STATE->resources[3] = D_80090272;
        D5F2_STATE->resources[0] = D5F2_STATE->resources[1] = D_80090266;
    } else {
        D5F2_STATE->resources[2] = D5F2_STATE->resources[3] = D_80090272;
        D5F2_STATE->resources[0] = D5F2_STATE->resources[1] = D_80090262;
    }
    level = value * 255 - 0x2CD30;
    i = level / 480;
    if (i < 0) {
        i = 0;
    } else if (i > 255) {
        i = 255;
    }
    redA = ((i * -151) >> 8) + 255;
    greenA = ((i * -164) >> 8) + 255;
    blueA = 255;
    redB = ((i * -97) >> 8) + 255;
    greenB = ((i * -94) >> 8) + 255;
    blueB = ((i * -91) >> 8) + 255;
    for (i = 0; i < D5F2_STATE->count; i++) {
        if (i < 208) {
            buffer[i].r = (base[i].r * redA) >> 8;
            buffer[i].g = (base[i].g * greenA) >> 8;
            buffer[i].b = (base[i].b * blueA) >> 8;
        } else if (i >= 220) {
            buffer[i].r = redA;
            buffer[i].g = greenA;
            buffer[i].b = blueA;
        } else {
            buffer[i].r = redB;
            buffer[i].g = greenB;
            buffer[i].b = blueB;
        }
    }
    ticks = frameTicks;
    if (level >= 0x2CE2F) {
        D5F2_STATE->fieldAC = 0.0f;
    } else if (level >= 0x1DF1F) {
        if (fabsf(D5F2_STATE->fieldAC) < 0.6f) {
            D5F2_STATE->fieldAC = 0.6f;
        }
    } else if (D5F2_STATE->timer != 0) {
        timer = D5F2_STATE->timer - frameTicks;
        if (timer <= 0) {
            timer = 0;
            D5F2_STATE->fieldAC = 0.2f;
            D5F2_STATE->fieldA8 = D5F2_STATE->fieldAC * ticks;
        }
        D5F2_STATE->timer = timer;
    }
    step = D5F2_STATE->fieldAC * ticks;
    D5F2_STATE->fieldA8 += step;
    if (D5F2_STATE->fieldA8 > 2.0f) {
        D5F2_STATE->fieldAC = -D5F2_STATE->fieldAC;
        D5F2_STATE->fieldA8 = 4.0f - D5F2_STATE->fieldA8;
    } else if (D5F2_STATE->fieldA8 < -2.0f) {
        D5F2_STATE->fieldAC = -D5F2_STATE->fieldAC;
        D5F2_STATE->fieldA8 = -4.0f - D5F2_STATE->fieldA8;
    } else if (D5F2_STATE->timer == 0 && level < 0x1DE20 && D5F2_STATE->fieldA8 >= 0.0f &&
               D5F2_STATE->fieldA8 < step) {
        D5F2_STATE->timer = (randomU32() & 0x3F) + 0x3C;
        D5F2_STATE->fieldA8 = 0.0f;
        D5F2_STATE->fieldAC = 0.0f;
    }
    if (level >= 0x2CD30 && D5F2_STATE->fieldA0 > -22.0f) {
        D5F2_STATE->fieldA4 -= 0.25f * frameTicks;
        D5F2_STATE->fieldA0 += D5F2_STATE->fieldA4;
    }
}
