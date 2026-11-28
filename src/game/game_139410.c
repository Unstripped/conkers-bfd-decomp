#include "types.h"

/*
 * Reviewed source unit: src/game/game_139410.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_view_command_cores.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1510BF60
 * - func_1510C8A8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct { s16 x, y; } Game139410Point;
typedef struct {
    u8 pad0[8];
    s16 x, y;
    u8 padC[4];
} Game139410Vertex;
typedef struct {
    Game139410Point *primary, *secondary;
    u8 primaryCount, secondaryCount, primaryIndex, secondaryIndex;
    u8 disabled, padD;
    u16 phase, rate, amplitude;
} Game139410Record;
typedef struct {
    Game139410Vertex *primary, *secondary;
} Game139410Buffers;

extern Game139410Record *D_800D9E60[];
extern u8 D_800D9E64;
extern Game139410Buffers D_800B0E10;
extern s32 frameTicks;
extern f32 D_800A2CC0;
void *func_10003C40(s32, s32, s32, s32);
s32 func_1510BF60(s32, s32, Game139410Vertex **, s32);
extern s32 D_800B0E00;
extern s32 D_800B0E04;
extern s32 D_800917B8;

#ifdef NON_MATCHING
extern u32 D_800B0E58[];
s32 func_1510D0EC(s32, s32 *, s32, s32);

#define D2E2Op(p) (*(s8 *)(s32)(p))
#define D2E2W0(p) (*(u32 *)(s32)(p))
#define D2E2W1(p) (*(u32 *)((s32)(p) + 4))
s32 func_1510BF60(s32 arg0, s32 texture, Game139410Vertex **out, s32 skip) {
    s32 state;
    s32 size;
    s32 depth;
    s32 flag;
    Game139410Vertex *base;
    s32 maxIndex;
    s8 op;
    s32 i;
    s32 vals[12];
    s32 n;
    s32 count;

    func_1510D0EC(texture, &size, 3, 0);
    *out = NULL;
    state = 0;
    maxIndex = 0;
    depth = 0;
    flag = 0;
    for (;;) {
        op = D2E2Op(arg0);
        if (state == 0) {
            if (op == -0x21) {
                return 0;
            }
            if (op == -3 && D2E2W1(arg0) == D_800B0E58[texture] && skip-- < 1) {
                state++;
            }
        } else if (state == 1) {
            s32 found;

            found = 0;
            if (op != 5 && op != 6 && (op >> 4) != 1) {
                for (;;) {
                    if (op == 1) {
                        found = 1;
                        break;
                    }
                    op = D2E2Op(arg0 + 8);
                    arg0 += 8;
                    if (op == 5 || op == 6 || (op >> 4) == 1) {
                        break;
                    }
                }
            }
            state++;
            if (found == 0) {
                flag = 1;
                if (op != 1) {
                    do {
                        if (op == -3) {
                            depth--;
                        }
                        op = D2E2Op(arg0 - 8);
                        arg0 -= 8;
                    } while (op != 1);
                }
            }
            arg0 -= 8;
            continue;
        } else if (state == 2) {
            if (op == -0x21) {
                break;
            }
            if (op == -3) {
                depth++;
                if (depth > 0) {
                    break;
                }
            } else if (op == 1) {
                maxIndex = 0;
                base = (Game139410Vertex *)D2E2W1(arg0);
                if (*out == 0 || base < *out) {
                    *out = base;
                }
            } else if (op == 5 || op == 6 || (op >> 4) == 1) {
                s32 lowest;
                s32 pad; // FAKE: frame word (target local area is one word larger)

                if (op == 5) {
                    n = 3;
                    vals[0] = (D2E2W0(arg0) >> 16) & 0xFF;
                    vals[1] = (D2E2W0(arg0) >> 8) & 0xFF;
                    vals[2] = D2E2W0(arg0) & 0xFF;
                    for (i = 0; i < n; i++) {
                        vals[i] >>= 1;
                    }
                } else if (op == 6) {
                    n = 6;
                    vals[0] = (D2E2W0(arg0) >> 16) & 0xFF;
                    vals[1] = (D2E2W0(arg0) >> 8) & 0xFF;
                    vals[2] = D2E2W0(arg0) & 0xFF;
                    vals[3] = (D2E2W1(arg0) >> 16) & 0xFF;
                    vals[4] = (D2E2W1(arg0) >> 8) & 0xFF;
                    vals[5] = D2E2W1(arg0) & 0xFF;
                    for (i = 0; i < n; i++) {
                        vals[i] >>= 1;
                    }
                } else {
                    n = 12;
                    vals[0] = (D2E2W1(arg0) >> 25) & 0x1F;
                    vals[1] = (D2E2W1(arg0) >> 20) & 0x1F;
                    vals[2] = (D2E2W1(arg0) >> 15) & 0x1F;
                    vals[3] = (D2E2W1(arg0) >> 10) & 0x1F;
                    vals[4] = (D2E2W1(arg0) >> 5) & 0x1F;
                    vals[5] = D2E2W1(arg0) & 0x1F;
                    vals[6] = (D2E2W0(arg0) >> 10) & 0x1F;
                    vals[7] = (D2E2W0(arg0) >> 5) & 0x1F;
                    vals[8] = D2E2W0(arg0) & 0x1F;
                    vals[9] = (D2E2W0(arg0) >> 23) & 0x1F;
                    vals[10] = (D2E2W0(arg0) >> 18) & 0x1F;
                    vals[11] = ((D2E2W0(arg0) >> 15) & 7) * 4 + ((D2E2W1(arg0) >> 30) & 3);
                }
                for (i = 0; i < n; i++) {
                    if (maxIndex < vals[i]) {
                        maxIndex = vals[i];
                    }
                }
                if (depth == 0) {
                    lowest = vals[0];
                    if (flag != 0) {
                        for (i = 1; i < n; i++) {
                            if (vals[i] < lowest) {
                                lowest = vals[i];
                            }
                        }
                        *out += lowest & 0xFF;
                        flag = 0;
                    }
                }
            }
        }
        arg0 += 8;
    }
    count = (maxIndex + 1) + base - *out;
    return count;
}
#undef D2E2Op
#undef D2E2W0
#undef D2E2W1
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_139410/func_1510BF60.s")
#endif

Game139410Record *func_1510C4AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Game139410Vertex *vertices;
    s32 count;
    s32 i;
    Game139410Record *record;

    if ((s32)D_800D9E64 > 0) {
        return NULL;
    }
    record = func_10003C40(0x14, 1, 0, 0);
    if (record == NULL) {
        return NULL;
    }
    D_800D9E60[D_800D9E64++] = record;
    record->disabled = arg1;
    record->primary = NULL;
    record->secondary = NULL;
    record->phase = 0;
    record->rate = arg2;
    record->amplitude = arg3;
    count = func_1510BF60(D_800B0E00, arg0, &vertices, 0);
    if (count != 0) {
        record->primaryCount = count;
        record->primaryIndex = vertices - D_800B0E10.primary;
        record->primary = func_10003C40(count * 4, 1, 0, 0);
        for (i = 0; i < count; i++) {
            record->primary[i].x = vertices[i].x;
            record->primary[i].y = vertices[i].y;
        }
    }
    count = func_1510BF60(D_800B0E04, D_800917B8, &vertices, 0);
    if (count != 0) {
        record->secondaryCount = count;
        record->secondaryIndex = vertices - D_800B0E10.secondary;
        record->secondary = func_10003C40(count * 4, 1, 0, 0);
        for (i = 0; i < count; i++) {
            record->secondary[i].x = vertices[i].x;
            record->secondary[i].y = vertices[i].y;
        }
    }
    return record;
}
f32 func_15047D60(f32);
f32 func_15047C00(f32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1510C8A8 CURRENT (2898) */
void func_1510C8A8(void) {
    volatile s16 carryX;
    volatile s16 carryY;
    s32 offsetX, offsetY;
    Game139410Record **cursor;
    Game139410Record *record;
    Game139410Vertex *buffer, *vertex;
    s32 entry, index;
    s32 sourceOffset;
    u16 phase;
    f32 angle, cosine, sine, scale;
    f32 amplitude;

    cursor = D_800D9E60;
    entry = 0;
    if ((s32)D_800D9E64 > 0) {
        scale = D_800A2CC0;
        offsetY = carryY;
        offsetX = carryX;
        do {
            record = *cursor;
            if (record->disabled == 0) {
                if (record->primary != 0) {
                    phase = record->phase + record->rate * (u32)frameTicks;
                    record->phase = phase;
                    buffer = D_800B0E10.primary + record->primaryIndex;
                    angle = (f32)(u32)phase * scale;
                    index = 0;
                    cosine = func_15047D60(angle);
                    sine = func_15047C00(angle);
                    vertex = buffer;
                    sourceOffset = 0;
                    amplitude = (f32)(u32)record->amplitude;
                    offsetX = (s16)(s32)(amplitude * cosine);
                    offsetY = (s16)(s32)(amplitude * sine);
                    if ((s32)record->primaryCount > 0) {
                        do {
                            index++;
                            vertex++;
                            vertex[-1].x = ((Game139410Point *)((u8 *)record->primary + sourceOffset))->x + offsetX;
                            vertex[-1].y = ((Game139410Point *)((u8 *)record->primary + sourceOffset))->y + offsetY;
                            sourceOffset += 4;
                        } while (index < (s32)record->primaryCount);
                    }
                }
                index = 0;
                if (record->secondary != 0) {
                    buffer = D_800B0E10.secondary + record->secondaryIndex;
                    if ((s32)record->secondaryCount > 0) {
                        vertex = buffer;
                        sourceOffset = 0;
                        do {
                            index++;
                            vertex++;
                            vertex[-1].x = ((Game139410Point *)((u8 *)record->secondary + sourceOffset))->x + offsetX;
                            vertex[-1].y = ((Game139410Point *)((u8 *)record->secondary + sourceOffset))->y + offsetY;
                            sourceOffset += 4;
                        } while (index < (s32)record->secondaryCount);
                    }
                }
            }
            entry++;
            cursor++;
        } while (entry < (s32)D_800D9E64);
        carryY = offsetY;
        carryX = offsetX;
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1510C8A8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_139410/func_1510C8A8.s")
