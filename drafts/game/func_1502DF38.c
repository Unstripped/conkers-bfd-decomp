// func_1502DF38 (src/game/game_58F80.c): stage 3: full=47 text=42 reloc=5 shape=15 (360 vs 362 lines); D3A from 114: matrix[3][3] = 1.0f in both arms; best declared 6th (home 0x70 = target spill slot); init = D_80096EFC loaded before the y_scale test; f32 (*rows)[4] 2D rows (removed the i*16 LFTR IV in loop B); sqrt sum r0²+r1²+r2² left-assoc; value = linkedActorSlot - 1 index (explicit addiu v1,a0,-1); int 0 stores in the parent==0 arm (fresh mtc1 zero,f0). open: 2 insns short: path-B end needs mtc1/nop/swc1 then b with lw arg1 in the delay slot (block boundary before the b?), parent path folds -812 differently (target addu v1,t6,actors; lw -344(v1); addiu a0,v1,-812; parent in a0), link v0 vs v1, scale f0 vs f2, ring t7/t9 shifts

extern s32 D_80082FA4;
extern u8 currentActorIndex;
extern f32 D_80096EF8;
extern f32 D_80096EFC;
extern s32 D_800CC4A4;
void func_1502DB84(f32 *, s32);
void *func_15072208(void *, s32);
void func_150A9B0C(f32 *, s32, s32, s32, f32, f32, f32);
extern void func_10023A10(void *, void *, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_1502DF38(s32 index, s32 arg1) {
    f32 matrix[4][4];
    struct127 *actor;
    struct127 *parent;
    f32 (*rows)[4];
    u8 *link;
    s32 draw;
    s32 best;
    s32 i;
    s32 j;
    s32 value;
    f32 init;
    f32 scale;

    actor = &GAME58F80_ACTORS[index];
    draw = 1;
    if (actor->xz_scale == 0.0f) {
        init = D_80096EF8;
        actor->xz_scale = init;
        actor->unk154 = init;
    }
    init = D_80096EFC;
    if (actor->y_scale == 0.0f) {
        actor->y_scale = init;
        actor->unk158 = init;
    }
    if ((actor->pad66 & 0x20) == 0x20) {
        draw = 0;
    } else {
        draw = 1;
    }
    link = *(u8 **)((u8 *)actor + 0x31C);
    if (link != 0 && link[0x197] != 0) {
        draw = 0;
    }
    if ((1 << index) & D_800C3E74) {
        draw = 0;
    }
    if (actor->id == 0x8A) {
        parent = func_15072208(actor, 0);
        if (parent != 0) {
            link = *(u8 **)((u8 *)parent + 0x31C);
            if (link != 0 && link[0x197] != 0) {
                draw = 0;
            }
        }
    }
    if (draw != 0) {
        if ((actor->unk74 & 0xF) == 0xF) {
            return;
        }
        best = 0;
        i = 0;
        if (D_80082FA4 >= 0) {
            do {
                value = func_1506196C((u8 *)actor, i);
                if (best < value) {
                    best = value;
                }
                i++;
            } while (D_80082FA4 >= i);
        }
        if (best == 0) {
            return;
        }
    }
    currentActorIndex = index;
    if (actor->linkedActorSlot != 0 && (actor->unk101 & 0x10) == 0) {
        value = actor->linkedActorSlot - 1;
        rows = (f32 (*)[4])*(s32 *)((u8 *)&D_800CC4A4 + value * 0x32C);
        if (rows == 0) {
            return;
        }
        rows = (f32 (*)[4])((u8 *)rows + (actor->unk5C << 6));
        if ((actor->unk101 & 4) == 0) {
            for (i = 0; i < 3; i++) {
                if (i == 1) {
                    scale = actor->y_scale;
                } else {
                    scale = actor->xz_scale;
                }
                for (j = 0; j < 3; j++) {
                    matrix[i][j] = rows[i][j] * scale;
                }
                matrix[i][3] = 0.0f;
                matrix[3][i] = rows[3][i];
            }
            matrix[3][3] = 1.0f;
        } else {
            for (i = 0; i < 3; i++) {
                scale = sqrtf(rows[i][0] * rows[i][0] + rows[i][1] * rows[i][1] + rows[i][2] * rows[i][2]);
                if (i == 1) {
                    scale = actor->y_scale / scale;
                } else {
                    scale = actor->xz_scale / scale;
                }
                for (j = 0; j < 3; j++) {
                    matrix[i][j] = rows[i][j] * scale;
                }
                matrix[i][3] = 0.0f;
                matrix[3][i] = rows[3][i];
            }
            matrix[3][3] = 1.0f;
        }
    } else {
        scale = actor->xz_scale;
        func_150A9B0C(&matrix[0][0], *(s32 *)((u8 *)actor + 0xB8), *(s32 *)((u8 *)actor + 0x40), *(s32 *)((u8 *)actor + 0xC4), scale, actor->y_scale, scale);
        if ((actor->unk101 & 0x10) != 0) {
            parent = &GAME58F80_ACTORS[actor->linkedActorSlot - 1];
            rows = (f32 (*)[4])parent->matrices;
            if (rows == 0) {
                matrix[3][0] = 0;
                matrix[3][1] = 0;
                matrix[3][2] = 0;
            } else {
                rows = (f32 (*)[4])((u8 *)rows + (actor->unk5C << 6));
                matrix[3][0] = rows[3][0];
                matrix[3][1] = rows[3][1];
                matrix[3][2] = rows[3][2];
            }
        } else {
            parent = actor;
            matrix[3][0] = actor->x_position;
            matrix[3][1] = actor->y_position + actor->y_scale * *(f32 *)((u8 *)actor + 0xC8);
            matrix[3][2] = actor->z_position;
        }
        if (parent->unk2D0 != 0 && *(s32 *)((u8 *)parent->unk2D0 + 0x28) == 0) {
            matrix[3][1] += (f32)parent->unkCC;
        }
    }
    if (arg1 != 0) {
        actor->matrices = (struct255 *)D_800C3E88.field_0;
        func_10023A10(&matrix[0][0], actor->matrices, 0x40);
        D_800C3E88.field_0 += 0x40;
        D_800C3E7A = (u16)D_800C3E7A + 1;
    } else {
        func_1502DB84(&matrix[0][0], index);
    }
}
