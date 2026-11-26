// func_150619A8 (src/game/game_83300.c): stage 3: full=46 text=40 reloc=2 shape=33; explicit shift spelling of *812 gives the target chain; uopt hoists &actors (s7) and 812 where target keeps per-iteration lui/addiu and saves only s0-s6; use extern actors not D_800CC2D0; slot-struct/row-type/cast/operand-order/permuter did not kill the hoist.
extern u8 actors[];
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
    s32 n;

    count = 0;
    actor = actors;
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
            n = *id;
            entry = (u8 *)&actors + (((((((((n << 2) - n) << 2) + n) << 2) - n) << 2) - n) << 2);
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
