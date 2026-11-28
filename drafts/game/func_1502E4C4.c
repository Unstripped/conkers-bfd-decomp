// func_1502E4C4 (src/game/game_58F80.c): stage 4: full=8 text=6 reloc=0 shape=6 (374 vs 374 lines); D2G2: (1) radius=conv; xz=load; radius*=xz; y=load; floats[2]=conv*y puts xz/y loads after the join; (2) while (maxPlayerIndex >= ++i) moves the max load before the IV increments (beqz delay slot). open: sw v0,84(sp) after the sb (as1probe: moving record before lbu D_800C3638 gives -2; no C found), lui t1 hoisted above lhu, f8/f10 ring swap of floats[1]/y_position loads in loop
extern u16 D_800D2340;
extern u8 D_800D9C10[];
extern s32 D_800BE628;
extern u8 D_800C3660;
extern f32 D_80096F00;
extern void *modelInfoTable[];
s32 func_1503F904(void *, s32, s32);
void func_1502E9FC(s32, s32);
void func_1506160C(u8 *, u8, u8, u8, u8);
s32 func_150A6360(s32, void *, f32, f32, f32, f32, f32, f32);

void func_1502E4C4(s32 index) {
    struct127 *actor;
    s32 mask;
    s32 id;
    s32 maxHit;
    f32 radius;
    f32 floats[3];
    s32 i;
    s32 failed;
    s32 limit;
    s32 hit;
    s32 value;
    f32 xz;
    s32 old;
    f32 y;
    s32 action;
    u16 kind;
    s32 slot;

    mask = 1;
    actor = (struct127 *)((u32)&actors + index * 0x32C);
    id = actor->id;
    if (actor->unk5 == 7) {
        actor->unk74 &= ~0xF;
        return;
    }
    old = actor->unk74;
    actor->unk74 |= 0xF;
    if ((D_800C3638 == 0 || D_800C3656 != 0 || func_150229E4(actor) != 0) &&
        ((slot = *((u8 *)actor + 0x127)) == 0xFF || (D_800D2340 & (1 << slot))) &&
        (actor->unk101 & 1) != 1 && actor->unk7 != 0) {
        if (actor->linkedActorSlot != 0) {
            actor->unk74 = GAME58F80_ACTORS[actor->linkedActorSlot - 1].unk74;
            return;
        }
        radius = (f32)(u32)*(u16 *)((u8 *)modelInfoTable[id] + 0xE);
        xz = actor->xz_scale;
        radius = radius * xz;
        y = actor->y_scale;
        floats[2] = (f32)(u32)*(u16 *)((u8 *)modelInfoTable[id] + 0xE) * y;
        floats[1] = (f32)(*(s16 *)((u8 *)modelInfoTable[id] + 0x10) + actor->unkCC) * y;
        {
            f32 *rangeOut = (f32 *)((u8 *)actor + 0x270);
            *rangeOut = radius;
        }
        value = *(u16 *)((u8 *)actor + 0x10);
        if (D_800C35EA == 1 && D_800C3660 == 0) {
            value = 0;
        }
        maxHit = 0;
        if (actor->unk101 & 0x80) {
            floats[0] = 0.0f;
        } else {
            kind = *(u16 *)((u8 *)modelInfoTable[id] + 0x3E);
            if (kind == 0) {
                floats[0] = (f32)*(s16 *)((u8 *)actor + 0xE4);
            } else if (kind == 1) {
                floats[0] = 0.0f;
            } else {
                floats[0] = (f32)(u32)kind * xz;
            }
        }
        i = 0;
        if (maxPlayerIndex >= 0) {
            do {
                s32 view = D_800BE628 + i * 0x180;
                u8 *clip = D_800D9C10 + i * 0x40;

                failed = 0;
                if ((*(u8 **)((u8 *)cameras + i * 0x9A0 + 0x3D4))[0x197] != 0) {
                    limit = 100000;
                } else {
                    limit = value;
                }
                hit = func_150A6360(view, clip, actor->x_position, actor->y_position + floats[1], actor->z_position, radius, floats[2], D_80096F00);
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
                        func_1506160C((u8 *)actor, action, 0, 0, i);
                    } else {
                        *((u8 *)actor + 0xF) |= (1 << i) * 0x10;
                        func_1506160C((u8 *)actor, 9, 0, 0, i);
                        action = -1;
                    }
                    if ((actor->unkF8 & 0x800000) && action != 8 && D_800C35EA != 1 && func_1503F904(actor, i, old) != 0) {
                        failed = 1;
                    }
                } else {
                    action = 10;
                }
                if (action != -1) {
                    func_1506160C((u8 *)actor, action, 1, 0, i);
                }
                if (failed == 0) {
                    actor->unk74 &= ~mask;
                }
                if (func_1506196C((u8 *)actor, i) == 0) {
                    actor->unk74 |= mask;
                }
                mask *= 2;
            } while (maxPlayerIndex >= ++i);
        }
        func_1502E9FC((s32)actor, maxHit);
        if (*(u8 **)((u8 *)actor + 0x318) != 0 && (*(s32 *)(*(u8 **)((u8 *)actor + 0x318) + 0x2C) == 0x10000 || (*(u8 **)((u8 *)actor + 0x31C))[0x197] != 0)) {
            actor->unk74 |= 1 << index;
        }
        if (D_800C35EA != 1) {
            if (*((u8 *)actor + 0x2FC) != 0) {
                actor->unk74 |= *((u8 *)actor + 0x2FC);
            }
        }
    }
}
