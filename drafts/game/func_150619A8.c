// func_150619A8 (src/game/game_83300.c): stage 3: full=46 text=40 reloc=2 shape=33; frame 0x88 vs 0x80 (106 vs 109 insns). uopt hoists &D_800CC2D0 into s8 and const 812 into s7 (multu) where target has per-loop lui/addiu and sll/subu chain; structure otherwise matches. Tried indexed/pointer-walk loop1, u8*/s32 index, ixa cast; permuter 600s gave no hint.
extern u8 D_800CC2D0[];
void func_150617BC(u8 *);
s32 func_150623F4(u8 *);
void *func_15083E90(u8);

void func_150619A8(void) {
    u8 list[25];
    s32 count;
    s32 i;
    s32 j;
    u8 *actor;
    u8 *entry;
    u8 *scan;
    u8 *id;
    u8 *other;

    count = 0;
    actor = D_800CC2D0;
    for (i = 0; i < 0x19; i++, actor += 0x32C) {
        if (*(s32 *)actor != 0) {
            if (actor[0x2FD] != 0) {
                actor[0x2FD] -= 1;
            }
            func_150617BC(actor);
            if (func_150623F4(actor) != 0) {
                actor[0x2FA] |= 1;
            } else {
                actor[0x2FA] &= ~1;
                if (actor[0x20B] != 0 || actor[0x20C] != 0 || actor[0x20D] != 0 || actor[0x20E] != 0) {
                    list[count] = i;
                    count++;
                }
            }
        }
    }
    if (count != 0) {
        id = list;
        for (i = 0; i < count; i++, id++) {
            entry = (u8 *)&D_800CC2D0 + *id * 0x32C;
            scan = entry;
            for (j = 0; j < 4; j++, scan++) {
                if (scan[0x20B] != 0) {
                    other = func_15083E90(scan[0x20B]);
                    if (other != 0 && (other[0x2FA] & 1)) {
                        entry[0x2FA] |= 1;
                        break;
                    }
                }
            }
        }
    }
}
