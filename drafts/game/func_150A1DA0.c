// func_150A1DA0 (src/game/game_CDE80.c): stage 3: full=259 text=259 reloc=0 shape=181 (D5C3, base deff6ac5; 402 = 402 insns now, frame 0x78 vs 0x60; needs GameCDE80Zone padA[2] -> s16 fieldA). New vs D5C (296): sn assigned before cs (target cs=field30 f12, sn=field2C f2), one s16 moved to the end of the declarations (8 s16 above the f32s puts fpx/tpz/zx/zy/zz at the target's frame-relative slots), and the switch cases end in break with ONE shared final return 1 (the target's L23CC 'li v0,1' before the epilogue; as1 turns case 0/1 branches into beql END; li v0,1) except case 3's inner return 1 after the last test (16-combo return/break grid: only this and m0010 give 402 insns). Remaining: fx (0x44) and tz (0x40) are uncoloured/split in the target (fx stored+reloaded in every case; (f32)dy cvt in f16, tz f18 with a 0x40 store in case 3) but coloured f16/f18 here with three spill temps 0x24-0x2C below zz (the 0x18 frame surplus); actor a0 (target a3: a0-a2 forbidden in its range, a3=0 for case 0 moves into the case block); s16 rz/ry/px/pz register layout in case 3 untested. Tried: separate fy var for the dy copy (no change), decl order sn/cs (no change). Files .scratch/D5C3/mda0.txt, fda0.txt, split1da0.sh (per-case insn counts).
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
    s16 ry;

    if (((GameCDE80Zone *)arg1)->disabled == 1 || actor == NULL || arg1 == 0) {
        return 1;
    }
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
                    ry = fx * cs + tz * sn;
                    if (ry < ((GameCDE80Zone *)arg1)->field8 && ry > 0) {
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
                ry = fx * cs + tz * sn;
                t = (f32)pz / (f32)(pz - rz);
                if (fabsf((f32)px + t * (f32)(dx - px)) < (f32)((GameCDE80Zone *)arg1)->radius) {
                    py = fpx * cs + tpz * sn;
                    t = (f32)py + t * (f32)(ry - py);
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
