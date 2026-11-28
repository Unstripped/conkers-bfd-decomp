// func_1502E4C4 (src/game/game_58F80.c): stage 3: full=241 text=242 reloc=2 shape=75; first full draft from asm (4 insn over, frame 0x78 vs 0x90, old-spill 0x68 vs 0x54); floats[4] local array, (f32)(u32) for u16, callee func_1503F904 used as s32 (matched def is void), func_1502E9FC needs a prototype before use
extern u16 D_800D2340;
extern u8 D_800D9C10[];
extern s32 D_800BE628;
extern u8 D_800C3660;
extern f32 D_80096F00;
extern void *D_800D1C90[];
s32 func_1503F904(void *, s32, s32);
void func_1502E9FC(s32, s32);
void func_1506160C(u8 *, u8, u8, u8, u8);
s32 func_150A6360(s32, void *, f32, f32, f32, f32, f32, f32);

void func_1502E4C4(s32 index) {
    struct127 *actor;
    s32 mask;
    s32 id;
    s32 old;
    s32 value;
    f32 floats[4];
    s32 maxHit;
    s32 i;
    s32 failed;
    s32 limit;
    s32 hit;
    s32 action;
    u8 *camera;
    u8 *model;
    f32 xz;
    f32 y;
    f32 energy;
    s32 slot;

    mask = 1;
    actor = &GAME58F80_ACTORS[index];
    id = actor->id;
    if (actor->unk5 == 7) {
        actor->unk74 &= ~0xF;
        return;
    }
    old = actor->unk74;
    actor->unk74 = old | 0xF;
    if ((D_800C3638 == 0 || D_800C3656 != 0 || func_150229E4(actor) != 0) &&
        ((slot = *((u8 *)actor + 0x127)) == 0xFF || (D_800D2340 & (1 << slot))) &&
        (actor->unk101 & 1) != 1 && actor->unk7 != 0) {
        slot = actor->linkedActorSlot;
        if (slot != 0) {
            actor->unk74 = GAME58F80_ACTORS[slot - 1].unk74;
            return;
        }
        model = D_800D1C90[id];
        energy = (f32)(u32)*(u16 *)(model + 0xE);
        xz = actor->xz_scale;
        y = actor->y_scale;
        floats[3] = energy * xz;
        floats[2] = energy * y;
        floats[1] = (f32)(*(s16 *)(model + 0x10) + actor->unkCC) * y;
        *(f32 *)((u8 *)actor + 0x270) = floats[3];
        value = *(u16 *)((u8 *)actor + 0x10);
        if (D_800C35EA == 1 && D_800C3660 == 0) {
            value = 0;
        }
        maxHit = 0;
        if (actor->unk101 & 0x80) {
            floats[0] = 0.0f;
        } else {
            model = D_800D1C90[id];
            hit = *(u16 *)(model + 0x3E);
            if (hit == 0) {
                floats[0] = (f32)*(s16 *)((u8 *)actor + 0xE4);
            } else if (hit == 1) {
                floats[0] = 0.0f;
            } else {
                floats[0] = (f32)(u32)hit * xz;
            }
        }
        i = 0;
        if (maxPlayerIndex >= 0) {
            do {
                failed = 0;
                camera = *(u8 **)((u8 *)cameras + i * 0x9A0 + 0x3D4);
                if (camera[0x197] != 0) {
                    limit = 100000;
                } else {
                    limit = value;
                }
                hit = func_150A6360(D_800BE628 + i * 0x180, D_800D9C10 + i * 0x40, actor->x_position, actor->y_position + floats[1], actor->z_position, floats[3], floats[2], D_80096F00);
                if (hit == 0) {
                    failed = 1;
                } else {
                    if (hit < 0) {
                        hit = -hit;
                    }
                    if (maxHit < hit) {
                        maxHit = hit;
                    }
                    if ((actor->pad66 & 0x80) != 0x80 && (f32)hit <= floats[0] && D_800C35EA != 1) {
                        failed = 1;
                    }
                }
                if (failed == 0) {
                    if (limit != 0 && i != index) {
                        if (limit < hit) {
                            action = 8;
                        } else {
                            action = 9;
                        }
                        func_1506160C((u8 *)actor, action & 0xFF, 0, 0, i);
                    } else {
                        *((u8 *)actor + 0xF) |= (1 << i) * 0x10;
                        action = -1;
                        func_1506160C((u8 *)actor, 9, 0, 0, i);
                    }
                    if ((actor->unkF8 & 0x800000) && action != 8 && D_800C35EA != 1 && func_1503F904(actor, i, old) != 0) {
                        failed = 1;
                    }
                } else {
                    action = 10;
                }
                if (action != -1) {
                    func_1506160C((u8 *)actor, action & 0xFF, 1, 0, i);
                }
                if (failed == 0) {
                    actor->unk74 &= ~mask;
                }
                if (func_1506196C((u8 *)actor, i) == 0) {
                    actor->unk74 |= mask;
                }
                mask *= 2;
                i++;
            } while (maxPlayerIndex >= i);
        }
        func_1502E9FC((s32)actor, maxHit);
        camera = *(u8 **)((u8 *)actor + 0x318);
        if (camera != 0 && (*(s32 *)(camera + 0x2C) == 0x10000 || (*(u8 **)((u8 *)actor + 0x31C))[0x197] != 0)) {
            actor->unk74 |= 1 << index;
        }
        if (D_800C35EA != 1) {
            slot = *((u8 *)actor + 0x2FC);
            if (slot != 0) {
                actor->unk74 |= slot;
            }
        }
    }
}
