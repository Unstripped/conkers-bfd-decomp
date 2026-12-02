// func_15054F74 (src/game/game_80B80.c): stage 6: full=24 text=24 reloc=0 shape=6 (D8B draft; D8I lever pass base 23821116; draft declares func_10010154 s32 like its definition and renames the actor view D8IActor80B80). DERIVED: exhaustive FIFO DP over the 0x4B arm (.scratch/D8I/dp4b.py: every interleaving of the x/z conversion chains, trunc.w.s scratch rotations, x half masked (andi as1 deletes) or not, or-operand free order, the mode lhu anywhere, and all 6 queue tails consistent with the earlier names) finds no ring assignment with <=3 hidden rotations (6 needed): the target's 'or t0' needs t0 at the queue front again after x-final's mfc1 t0 is freed at its sll. So the target arm is not a re-ordering / one extra andi of our statements: a ring register is held longer (extra live web) or the queue entering $33 differs beyond its tail. Next: compare free order in the 12/1B arms before $33 (ringfifo sim vs target names), then a statement that keeps one web live across the conversions.
s32 func_10010154(s32, void *, s32, s32, s32);

typedef struct D8IActor80B80 {
    u8 pad0[0x65];
    u8 controller;
    u8 pad66[0x32C - 0x66];
} D8IActor80B80;

void func_15054F74(u8 *arg0) {
    s32 value;

    if (arg0[4] == 12) {
        if (currentActorIndex + 1 != ((D8IActor80B80 *)&actors)[arg0[0x124]].controller) {
            if (arg0[0x232] == 0x12) {
                func_15052F9C(arg0, 50.0f, 0, 4, 0, 12, 0, 8, 0, 0);
                return;
            }
            if ((contactSlotMask & 1) && (*(s32 *)(arg0 + 0x25C) & 0x400)) {
                arg0[0x124] = 0;
                func_1505327C(arg0, 39.0f, 3.0f, 0x12, 0);
            }
        }
    } else if (arg0[4] == 0x4B) {
        f32 offsetX;
        f32 offsetY;
        f32 offsetZ;
        f32 x;
        f32 z;

        func_1505A184(*(u16 *)(arg0 + 0x7A) ^ 0x8000, 500.0f, 0.0f, &offsetX, &offsetZ, &offsetY);
        x = *(f32 *)(arg0 + 0x14);
        z = *(f32 *)(arg0 + 0x1C);
        *(s32 *)(arg0 + 0x2EC) = ((s32)((s16)z + offsetZ) & 0xFFFF) | (((s32)((s16)x + offsetX) & 0xFFFF) << 16);
        if (*(u16 *)(arg0 + 0x84) != 15) {
            value = (s16)yawFromXZDelta(*(f32 *)(&actors + 0x14) - x, z - *(f32 *)(&actors + 0x1C), 0);
        } else {
            value = (s16)(*(u16 *)(arg0 + 0x7A) - 0x800);
        }
        value -= *(u16 *)(arg0 + 0x7A);
        *(u16 *)(arg0 + 0x7A) += (s16)value / 3;
        *(f32 *)(arg0 + 0x14C) = 2.0f;
        *(f32 *)(arg0 + 0x150) = 2.0f;
        *(f32 *)(arg0 + 0x40) = 90.0f;
    } else if (arg0[4] == 0x1B || arg0[4] == 0x7E) {
        value = *(s32 *)(arg0 + 0x2E4);
        if (value != 0) {
            if (multiplayerActive != 0) {
                func_1508B20C(*(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18), *(f32 *)(arg0 + 0x1C), 900.0f);
                value = *(s32 *)(arg0 + 0x2E4);
            }
            if (frameTicks < value) {
                if (value >= 120 && value < frameTicks + 120) {
                    func_10010154(0x3A1, arg0, 0x7D00, 500, 1000);
                    value = *(s32 *)(arg0 + 0x2E4);
                }
                *(s32 *)(arg0 + 0x2E4) = value - frameTicks;
                return;
            }
            arg0[0x232] = 6;
            *(s32 *)(arg0 + 0x218) = 0;
        }
    }
}
