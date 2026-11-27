// func_1503A08C (src/game/game_64120.c): stage 5-6 (frame 0x70, instruction count 353 vs 352 matches except ring/regalloc): full=84 text=84 reloc=0 shape=10; remaining: sec1 len spill goes to temp 0x24 not named home 0x48 (target stores/reloads len at 0x48; sum expr must win f18 over len), ring phase t7 vs t6 from first else-branch sll, 127/len needs var inv (operand order cx*inv; block/func-scope inv adds a frame word), 1 extra insn; zero classes: compares 0.0f, stores int 0 per section; radius var home 0x38 slot, scale CSE temp 0x28
extern void *D_800D1C90[];
s32 func_1503D774(s32, void *);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);

typedef struct G64AModel {
    s16 field0;
    u8 pad2[0x24];
    u8 field26;
    u8 pad27[9];
    s8 field30;
    u8 pad31[9];
    u8 field3A;
} G64AModel;

typedef struct G64AActor {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0xF];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x130];
    f32 scale;
    u8 pad154[0x50];
    s16 field1A4;
    s16 field1A6;
    s16 field1A8;
    s16 field1AA;
    s16 field1AC;
    s16 field1AE;
    s16 field1B0;
    s16 field1B2;
    s16 field1B4;
    s16 field1B6;
    s8 field1B8;
    s8 field1B9;
    s8 field1BA;
    u8 pad1BB[0x19];
    f32 *field1D4;
    u8 pad1D8[0xF2];
    u8 field2CA;
} G64AActor;

void func_1503A08C(G64AActor *actor) {
    G64AModel *model;
    f32 *rows;
    f32 cx, cy, cz;
    f32 norm;
    f32 ax, ay, az;
    f32 len;
    f32 bx, by, bz;
    s32 radius;
    s16 height, width, depth;

    if (actor->kind != 0xFF) {
        if (actor->field1D4 != 0 && D_800D1C90[actor->kind] != 0) {
            if (func_1503D774(actor->kind, 0) == 0) {
                model = D_800D1C90[actor->kind];
                rows = (f32 *)((u8 *)actor->field1D4 + (model->field26 << 6));
                len = (f32)(u32)model->field3A * actor->scale;
                if (len != 0.0f) {
                    cx = rows[0];
                    cy = rows[1];
                    cz = rows[2];
                    {
                        f32 sq = cx * cx + cy * cy + cz * cz;

                        norm = sq;
                        if (sq != 0.0f) {
                            norm = sqrtf(sq);
                        }
                    }
                    if (norm != 0.0f) {
                        norm = ((f32)(u32)model->field3A * actor->scale) / norm;
                    }
                    ax = cx * norm;
                    ay = cy * norm;
                    az = cz * norm;
                } else {
                    az = 0;
                    ay = 0;
                    ax = 0;
                }
                len = (f32)model->field0 * actor->scale;
                if (len != 0.0f) {
                    cx = rows[4];
                    cy = rows[5];
                    cz = rows[6];
                    norm = sqrtf(cx * cx + cy * cy + cz * cz);
                    if (norm != 0.0f) {
                        norm = len / norm;
                    }
                    bx = cx * norm;
                    by = cy * norm;
                    bz = cz * norm;
                } else {
                    bz = 0;
                    by = 0;
                    bx = 0;
                }
                cx = rows[8];
                cy = rows[9];
                cz = rows[10];
                len = (f32)model->field30 * actor->scale;
                if (len != 0.0f) {
                    norm = sqrtf(cx * cx + cy * cy + cz * cz);
                    if (norm != 0.0f) {
                        norm = len / norm;
                    }
                    cx = cx * norm;
                    cy = cy * norm;
                    cz = cz * norm;
                    actor->field1B8 = (s32)(cx * (127.0f / len));
                    actor->field1B9 = (s32)(cy * (127.0f / len));
                    actor->field1BA = (s32)(cz * (127.0f / len));
                } else {
                    norm = sqrtf(cx * cx + cy * cy + cz * cz);
                    if (norm != 0.0f) {
                        norm = 127.0f / norm;
                    }
                    actor->field1B8 = (s32)(cx * norm);
                    actor->field1B9 = (s32)(cy * norm);
                    actor->field1BA = (s32)(cz * norm);
                    cx = 0;
                    cy = 0;
                    cz = 0;
                }
                actor->field1A4 = (s32)(rows[12] + cx);
                actor->field1A6 = (s32)(rows[13] + cy);
                actor->field1A8 = (s32)(rows[14] + cz);
                actor->field1AA = (s32)(rows[13] + by);
                actor->field1AC = (s32)((f32)actor->field1A4 + ax + bx);
                actor->field1AE = (s32)((f32)actor->field1A6 + ay + by);
                actor->field1B0 = (s32)((f32)actor->field1A8 + az + bz);
                actor->field1B2 = (s32)(((f32)actor->field1A4 - ax) + bx);
                actor->field1B4 = (s32)(((f32)actor->field1A6 - ay) + by);
                actor->field1B6 = (s32)(((f32)actor->field1A8 - az) + bz);
            }
        } else {
            model = D_800D1C90[actor->kind];
            if (model != 0) {
                radius = model->field0;
            } else {
                radius = 0;
            }
            func_1507C3E0(actor, &height, &width, &depth);
            actor->field1A4 = (s32)actor->x;
            actor->field1AC = actor->field1A4;
            actor->field1B2 = actor->field1A4;
            actor->field1A6 = (s32)(actor->y + (f32)((height * 7) / 8));
            actor->field2CA = 0;
            actor->field1A8 = (s32)actor->z;
            actor->field1B0 = actor->field1A8;
            actor->field1B6 = actor->field1A8;
            actor->field1AA = (s32)((f32)actor->field1A6 + (f32)radius * actor->scale);
            actor->field1AE = actor->field1AA;
            actor->field1B4 = actor->field1AA;
        }
    }
}
