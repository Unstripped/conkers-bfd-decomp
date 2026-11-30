// func_1515D914 (src/game/game_18A8F0.c): stage 3: full=384 text=378 reloc=0 shape=166 (617 vs 615 insns, frame 0x148 vs 0x138, s1/s3 swapped: target s3=cursor s1=count); first pass from asm: E278+E43C tint loop, prev-colour blend, dist[11]/lights[12] insertion sort over lightList, E544-style DC28 command tail; distSq written inline (pos[k]-lpos[k] products) stops uopt copy-propagating it into the intensity test (named dx/dy/dz recomputed it); needs u8 field4/8/9/A/C view (lbu) and the sqrtf intrinsic pragma moved above it; next: frame words (4 extra), first-loop IV increment order, s-register order
/* D5E draft: needs Game18A8F0Light with u8 field4/field8/field9/fieldA/fieldC (lbu loads), u8 field30,
   s16 cachedPos[4][3] at 0x14; and func_1515E278's sqrtf/intrinsic declarations moved above this function. */
extern struct108 *cameras;
extern s8 D_800DCD30[][3];
void func_1515E278(s32, s32, s32, s32, u8 *, u32, s32);
void func_1515E43C(s32, s32, s32, s32, u8 *, u8 *, u8 *, u8 *);
void func_1515EC78(Game18A8F0Light *, s32, u8 *, s32, s32, s32, s32);
extern u8 D_800DCD40[];
f32 sqrtf(f32);
#pragma intrinsic (sqrtf)

u32 *func_1515D914(u32 *cursor, s32 view, s32 x, s32 y, s32 z, u32 colorFlags, s32 base, s32 count,
                   u8 *ambient, u8 *countOut, s32 mask, u8 *prevColor, s32 flags, Game18A8F0Light **lightsOut) {
    s32 i;
    s32 j;
    s32 numFound;
    s32 pad;
    s32 distSqUnused;
    s16 pos[3];
    u8 color[3];
    u8 tint[3];
    Game18A8F0Light *lights[12];
    s32 dist[11];
    s32 distSq;
    u8 colorA[3];
    u8 colorB[3];
    u8 amountA;
    u8 amountB;
    f32 len;
    f32 d[3];
    s32 lpos[3];
    u8 level;
    f32 *source;
    u8 *record;
    Game18A8F0Light *light;

    func_1515E278(x, y, z, mask, color, colorFlags, flags);
    if (flags & 2) {
        func_1515E43C(x, y, z, mask, colorA, colorB, &amountA, &amountB);
        for (i = 0; i < 3; i++) {
            level = (((0xFF - color[i]) * amountA) >> 8) + color[i];
            tint[i] = (colorA[i] * level) >> 8;
            level = (((0xFF - color[i]) * amountB) >> 8) + color[i];
            color[i] = (colorB[i] * level) >> 8;
        }
    }
    for (i = 0; i < 3; i++) {
        if (prevColor != NULL) {
            if (!(flags & 8)) {
                color[i] = (prevColor[i] * 3 + color[i]) >> 2;
            }
            prevColor[i] = color[i];
        }
        ambient[i] = ambient[i + 4] = color[i];
    }
    for (i = 0; i < count; i++) {
        dist[i] = 0x7FFFFFFF;
    }
    if (!(flags & 1)) {
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
    } else {
        d[0] = cameras[view].unk2BC - cameras[view].x_position;
        d[1] = cameras[view].unk2C0 - cameras[view].y_position;
        d[2] = cameras[view].unk2C4 - cameras[view].z_position;
        len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (len != 0) {
            len = 1000.0f / len;
            pos[0] = d[0] * len + x;
            pos[1] = d[1] * len + y;
            pos[2] = d[2] * len + z;
        } else {
            pos[0] = x;
            pos[1] = y;
            pos[2] = z;
        }
    }
    numFound = 0;
    for (light = lightList; light != NULL; light = light->next) {
        if (!(light->fieldC & (1 << view)) && !(flags & 0x20) && (light->field8 & 1)) {
            continue;
        }
        if (!(light->field8 & mask)) {
            continue;
        }
        if (light->field9 != 0) {
            continue;
        }
        if (light->fieldA & (1 << view)) {
            continue;
        }
        if (light->field4 == 0) {
            lpos[0] = light->x;
            if (lpos[0] != -0x8000) {
                lpos[1] = light->y;
                lpos[2] = light->z;
            } else {
                source = (f32 *)((light->z & 0xFFFF) | (light->y << 16));
                lpos[0] = source[0];
                lpos[1] = source[1];
                lpos[2] = source[2];
            }
            distSq = (pos[2] - lpos[2]) * (pos[2] - lpos[2]) + (pos[0] - lpos[0]) * (pos[0] - lpos[0]) + (pos[1] - lpos[1]) * (pos[1] - lpos[1]);
            if (!(flags & 4) && (light->intensity << 17) < distSq) {
                distSq = 0x7FFFFFFF;
            }
        }
        for (i = 0; i < count - 1; i++) {
            if (distSq < dist[i]) {
                for (j = count - 2; j > i; j--) {
                    dist[j] = dist[j - 1];
                    lights[j] = lights[j - 1];
                }
                dist[i] = distSq;
                lights[i] = light;
                if (numFound + 1 != count) {
                    numFound++;
                }
                break;
            }
        }
    }
    if (count != 0) {
        if (numFound & 1) {
            pad = 1;
            if (lightsOut != NULL) {
                lightsOut[numFound] = NULL;
            }
        } else {
            pad = 0;
        }
        if (countOut != NULL) {
            if (pad) {
                *countOut = (numFound + pad + 1) | 0x80;
            } else {
                *countOut = numFound + pad + 1;
            }
        }
        { u32 *command = cursor; cursor += 2; command[0] = 0xDB020000; command[1] = (numFound + pad + 1) * 0x30; }
    } else {
        if (countOut != NULL) {
            *countOut = numFound;
        }
        { u32 *command = cursor; cursor += 2; command[0] = 0xDB020000; command[1] = numFound * 0x30; }
    }
    if (count != 0) {
        record = (u8 *)(((drawBufferIndex * count + numFound) * 0x30) + base);
        record[8] = D_800DCD30[view][0];
        record[9] = D_800DCD30[view][1];
        record[10] = D_800DCD30[view][2];
        if (flags & 2) {
            record[4] = tint[0];
            record[0] = tint[0];
            record[5] = tint[1];
            record[1] = tint[1];
            record[6] = tint[2];
            record[2] = tint[2];
        } else {
            record[4] = 0;
            record[0] = 0;
            record[5] = 0;
            record[1] = 0;
            record[6] = 0;
            record[2] = 0;
        }
        record -= numFound * 0x30;
        for (i = 0; i < numFound; i++) {
            light = lights[i];
            if (lightsOut != NULL) {
                lightsOut[i] = light;
            }
            if (flags & 0x20) {
                light->fieldC |= 1 << view;
            }
            if (light->field4 == 0) {
                func_1515EC78(light, view, record, x, y, z, flags);
            }
            { u32 *command = cursor; cursor += 2; command[0] = ((((u32)(i * 0x30 + 0x60) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = (u32)record; }
            record += 0x30;
        }
        if (pad != 0) {
            u32 *command = cursor; cursor += 2; command[0] = ((((u32)(i * 0x30 + 0x60) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = (u32)D_800DCD40;
        }
        { u32 *command = cursor; cursor += 2; command[0] = ((((u32)((i + pad + 1) * 0x30U + 0x30) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = ((drawBufferIndex * count + i) * 0x30) + base; }
        { u32 *command = cursor; cursor += 2; command[0] = ((((u32)((i + pad + 2) * 0x30U + 0x30) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = (u32)ambient; }
    }
    return cursor;
}
