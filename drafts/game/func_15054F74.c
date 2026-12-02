// func_15054F74 (src/game/game_80B80.c): stage 6: full=33 text=31 reloc=0 shape=6; D7L first pass. Frame/BB/branch shape exact: 6 named words (function-scope value + 4B-arm block {offsetX,offsetY,offsetZ,x,z}; the block's .endb gives the target's 'b epilogue+4; lw ra' arm end, Q1650), Game80B80Actor struct-array view gives base-first addu, func_10010154 declared s32 (returns s32 per game_F15D0; void gave v0 for frameTicks vs target a0: a variable defined right after a value-returning call cannot take v0). Remaining: 4B arm 2EC block ring/schedule: target 'lhu t7,0x84' hoisted 2nd after trunc and ring names x t4/t5/t6 z t1/t2/t3 xs t0/t8 zs t6/t9 or t0; ours lhu late (t9) with t9/t0/t5/t6/t8; follow-on t-names in yaw/div join and 1B arm. packed-expression spellings (s16 temps, packed var, u32 casts, (u16) low half) all give identical code; a u16 mode var gives lhu early but coloured v0. FIFO model (ringfifo) finds no single-block emission order for that block: the target must have hidden ugen allocations (as1-deleted moves) or a different statement structure.
s32 func_10010154(s32, void *, s32, s32, s32);

typedef struct Game80B80Actor {
    u8 pad0[0x65];
    u8 controller;
    u8 pad66[0x32C - 0x66];
} Game80B80Actor;

void func_15054F74(u8 *arg0) {
    s32 value;

    if (arg0[4] == 12) {
        if (currentActorIndex + 1 != ((Game80B80Actor *)&actors)[arg0[0x124]].controller) {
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
        *(s32 *)(arg0 + 0x2EC) = ((s32)((s16)x + offsetX) << 16) | ((s32)((s16)z + offsetZ) & 0xFFFF);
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
