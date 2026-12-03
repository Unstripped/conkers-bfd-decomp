// func_150A1DA0 (src/game/game_CDE80.c): stage 3 (405 vs 401 insns) with 1 diagnostic FAKE: full=134 text=134 reloc=0 shape=76 (D8BK, base b8ef0230; needs GameCDE80Zone padA[2] -> s16 fieldA). Derived: the target frame 0x60 holds exactly 8 s16 + 12 f32 (64 bytes, no spill temps), so D5C3's 9th s16 'ry' is 'dy' reused (case 0 already reassigns dy); rz stays its own s16 (rz -> dz kills the (f32)dz copy-propagation into case 2's arm, fz then gets a home). Natural form (no FAKE): full=249, frame 0x70: one spill temp in case 3 for (f32)pz because tz (bit 110, adjsave 3.0) wins the FP tie against 197/201/214/274 and takes f18. Target: tz uncoloured (1 store at 0x40), fpz f18. A dead read 'if (tz && tz) {}' right after the entry return extends tz's range from entry and gives frame 0x60 with every home exact (fx 0x44 x10, tz 0x40 x1, fpx 0x38 x4, tpz 0x34 x3, zx/zy/zz). Natural source of tz's early liveness unknown (assignments of tz/t/fz/fx in the pad16 condition: 274-309). Remaining: actor in a0 vs target a3 (a0-a2 forbidden in the target's range; case 0 'move a3,zero' placement), case 0/2 cs/sn loads scheduled later (+2 load-delay nops each), case 1 dy arg register. cs-before-sn order 169 (worse). Literals none.
/* Needs GameCDE80Zone.padA[2] (0xA) declared s16 fieldA (lh 0xA in case 2). */
f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 func_150AD960(s32, s32, s32, s32);
extern f32 D_8009F644;

s32 func_150A1DA0(GameCDE80Actor *actor, s32 arg1, s32 arg2) {
    s16 dx;
    s16 dy;
    s16 dz;
    s16 extra;
    s16 px;
    s16 py;
    s16 pz;
    s16 rz;
    f32 cs;
    f32 sn;
    f32 fx;
    f32 tz;
    f32 fz;
    f32 fpx;
    f32 tpz;
    f32 fpz;
    f32 zx;
    f32 t;
    f32 zy;
    f32 zz;

    if (((GameCDE80Zone *)arg1)->disabled == 1 || actor == NULL || arg1 == 0) {
        return 1;
    }
    if (tz && tz) {} // FAKE: diagnostic: a read of tz from entry widens its live range so it loses the 3.0 FP tie (uncoloured, home 0x40) and fpz takes f18: frame 0x60 and every home as the target
    zx = ((GameCDE80Zone *)arg1)->x;
    dx = actor->x - zx;
    zy = ((GameCDE80Zone *)arg1)->y;
    dy = actor->y - zy;
    zz = ((GameCDE80Zone *)arg1)->z;
    dz = actor->z - zz;
    extra = arg2 ? *(s16 *)((u8 *)actor + 0xE4) : 0;
    if (!(((GameCDE80Zone *)arg1)->pad16 & 1) || (f32)(s32)actor->y - actor->field180 <= 5.0f) {
        switch (((GameCDE80Zone *)arg1)->flags & 3) {
        case 0:
            if (D_8009F644 < ((GameCDE80Zone *)arg1)->field0C || D_8009F644 < ((GameCDE80Zone *)arg1)->strength) {
                fx = dx;
                fz = dz;
                sn = ((GameCDE80Zone *)arg1)->field2C;
                cs = ((GameCDE80Zone *)arg1)->field30;
                dx = fx * cs - fz * sn;
                tz = fz * cs + fx * sn;
                sn = ((GameCDE80Zone *)arg1)->field24;
                cs = ((GameCDE80Zone *)arg1)->field28;
                fx = dy;
                dz = tz * cs - fx * sn;
                dy = fx * cs + tz * sn;
            }
            if (func_150AD960(dx, dz, 0, 0) < ((GameCDE80Zone *)arg1)->radius + extra && dy > 0 && dy < ((GameCDE80Zone *)arg1)->field8) {
                return 0;
            }
            break;
        case 1:
            if (func_150AD9A0(dx, dy, dz) < ((GameCDE80Zone *)arg1)->radius + extra) {
                return 0;
            }
            break;
        case 2:
            fx = dx;
            fz = dz;
            sn = ((GameCDE80Zone *)arg1)->field2C;
            cs = ((GameCDE80Zone *)arg1)->field30;
            dx = fx * cs - fz * sn;
            if (dx < ((GameCDE80Zone *)arg1)->radius + extra && -((GameCDE80Zone *)arg1)->radius - extra < dx) {
                tz = fz * cs + fx * sn;
                sn = ((GameCDE80Zone *)arg1)->field24;
                cs = ((GameCDE80Zone *)arg1)->field28;
                fx = dy;
                rz = tz * cs - fx * sn;
                if (rz < ((GameCDE80Zone *)arg1)->fieldA + extra && -((GameCDE80Zone *)arg1)->fieldA - extra < rz) {
                    dy = fx * cs + tz * sn;
                    if (dy < ((GameCDE80Zone *)arg1)->field8 && dy > 0) {
                        return 0;
                    }
                }
            }
            break;
        case 3:
            px = actor->field2C - zx;
            py = actor->field30 - zy;
            pz = actor->field34 - zz;
            fx = dx;
            fz = dz;
            sn = ((GameCDE80Zone *)arg1)->field2C;
            cs = ((GameCDE80Zone *)arg1)->field30;
            dx = fx * cs - fz * sn;
            fpx = px;
            fpz = pz;
            px = fpx * cs - fpz * sn;
            tz = fz * cs + fx * sn;
            tpz = fpz * cs + fpx * sn;
            fx = dy;
            sn = ((GameCDE80Zone *)arg1)->field24;
            cs = ((GameCDE80Zone *)arg1)->field28;
            rz = tz * cs - fx * sn;
            fpx = py;
            pz = tpz * cs - fpx * sn;
            if (pz < 0 && rz >= 0) {
                dy = fx * cs + tz * sn;
                t = (f32)pz / (f32)(pz - rz);
                if (fabsf((f32)px + t * (f32)(dx - px)) < (f32)((GameCDE80Zone *)arg1)->radius) {
                    py = fpx * cs + tpz * sn;
                    t = (f32)py + t * (f32)(dy - py);
                    if (0.0f <= t && t < (f32)((GameCDE80Zone *)arg1)->field8) {
                        return 0;
                    }
                    return 1;
                }
            }
            break;
        }
    }
    return 1;
}
