// func_150C3230 (src/game/game_EF410.c): stage 6 (parked NON_MATCHING in D8L copy): full=19 text=17 reloc=2 shape=3; only regalloc in the unk2E4 block: linked gets a0 / frameTicks v1 where target has linked v1 / frameTicks a0 (CSE'd &actors[slot-1] candidate takes v1 before linked); reloc 2 = D_800CC028 vs actors-0x2A8 (same address). Fixed: else-if chain + block-scoped kind (Q1812), if/else linked=NULL, u32 slot, reason declared before release. Tried slot s32/u8/u16, index via arg0->linkedActorSlot (no substitution but v0/v1 swap), decl orders.
void func_150C3230(struct127 *arg0) {
    u32 slot;
    s32 timer;
    struct127 *linked;
    s32 reason;
    GameEF410Release release;

    arg0->unkF8 |= 0x04000000;
    if (arg0->unk222 != 0 && arg0->linkedActorSlot == 0) {
        arg0->old_x_position = actors[arg0->unk124 - 1].x_position;
        arg0->old_y_position = actors[arg0->unk124 - 1].y_position;
        arg0->old_z_position = actors[arg0->unk124 - 1].z_position;
        arg0->unk222 = 0;
    }
    func_15059C84(arg0);
    func_1505A770(arg0);
    func_15058898((u8 *)arg0, *(s32 *)&arg0->old_y_position);
    actorResolveGroundContact((u8 *)arg0, arg0->unk180);
    if (arg0->heightAboveGround == 0.0f) {
        arg0->xz_velocity *= 0.5f;
    }
    slot = arg0->linkedActorSlot;
    if (slot != 0) {
        s32 kind;

        arg0->unk222 = slot;
        kind = actors[slot - 1].animationIndex.uh;
        if (kind == 0x1F9) {
            slot = 2;
        } else if (kind == 0x1FB) {
            slot = 3;
        } else {
            slot = 1;
        }
    } else {
        slot = 0;
    }
    actorStartAnimation(arg0, slot, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    slot = arg0->linkedActorSlot;
    if (slot != 0) {
        func_1507C324(arg0, &actors[slot - 1]);
    }
    if (arg0->unk2E4 != 0) {
        slot = arg0->linkedActorSlot;
        if (slot != 0) {
            linked = &actors[slot - 1];
            if (linked->interaction_state == 5) {
                arg0->linkedActorSlot = 0;
                arg0->unk2E4 = 0;
            }
        } else {
            linked = NULL;
        }
        if (multiplayerActive == 0 && D_800C35EA == 0 && arg0->linkedActorSlot == 0) {
            arg0->unk2E4 = 0;
        }
        if (frameTicks < arg0->unk2E4) {
            arg0->unk2E4 -= frameTicks;
            if (multiplayerActive != 0) {
                func_1508B20C(arg0->x_position, arg0->y_position, arg0->z_position, 900.0f);
            }
        } else {
            release.position.x = arg0->x_position;
            release.position.y = arg0->y_position;
            release.position.z = arg0->z_position;
            release.owner = &actors[arg0->unk124 - 1];
            release.index = arg0->linkedActorSlot;
            if (linked != NULL) {
                linked->stunned = 0;
                linked->immune = 0;
                if (linked->health != 0) {
                    linked->health = 1;
                }
            }
            if (multiplayerActive != 0) {
                reason = 0xB;
            } else {
                reason = 0xE;
            }
            func_1506AC8C(arg0, reason, &release);
            actorDestroy(arg0, 1);
        }
    }
}
