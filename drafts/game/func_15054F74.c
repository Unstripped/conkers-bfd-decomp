// func_15054F74 (src/game/game_80B80.c): stage 6: full=24 text=24 reloc=0 shape=6; D8B lever pass (base fe06c7c9). DERIVED: remaining diff is ugen ring NAMES only: renaming 28 ring fields in our t.G and re-running as1 gives full=0 (.scratch/D8B/rn.py + spec in .scratch/D8B/notes_15054F74.txt); the late 'lhu t9,0x84' is an as1 consequence (with t7 as1 hoists it). FIFO DP (.scratch/D8B/dp74.py) over our statement order needs >=4 hidden ring events: the 1B arm needs queue [15,9,10,11,..,12], so t6/t8 must be freed after the join's sra. as1 deletes a code-free mask/narrowing before a shift (andi 0xFFFF before sll 16; sll/sra/sll) and renames the producer to the later web, so '(x & 0xFFFF) << 16' is a hidden ring event (same lever matched func_1511F4D0). Grid over the pack (.scratch/D8B/v74_g_*.c, 16 forms: x half (s32)/(s32)&0xFFFF/(s16)/(s16)&0xFFFF before <<16, z half (s32)/(s16) & 0xFFFF, either operand order): best z|x with masked x (kept here, 24: lhu t7 hoisted as target, yaw/else arms match, but z is now converted first, FP order flipped), x|z masked x 29, x|z masked x + (s16)z 28; join variants ((s16)(v & 0xFFFF), (s16)(s16), s16 temp, re-read) and int ix/iz temps do not help. Next: keep x evaluated first with one more hidden event in the x half (or statement order of the join/float stores, derive by FIFO tail matching as for func_1511F4D0).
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
