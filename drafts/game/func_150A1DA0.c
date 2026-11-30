// func_150A1DA0 (src/game/game_CDE80.c): stage 2: full=296 text=296 reloc=0 shape=202 (D5C first C pass, 415 vs 402 insns, frame 0x70 vs 0x60). Behaviour decoded: return 1 unless zone->disabled!=1, actor, zone; s16 deltas dx/dy/dz (stack 0x5E/0x5C/0x5A) from f32 zone coords zx/zy/zz kept in memory (0x2C/0x24/0x20); extra = arg2 ? actor s16 @0xE4 : 0 (stack 0x58 across calls, ternary gives the target's b/lh delay slot); pad16&1 gate with 5.0f literal on (f32)(s32)actor->y - field180; switch flags&3: 0 = optional yaw/pitch rotation (D_8009F644 thresholds) then func_150AD960(dx,dz,0,0) < radius+extra && 0<dy<field8; 1 = func_150AD9A0 < radius+extra; 2 = box test |rotX|<radius+extra, |rotZ|<fieldA+extra, 0<rotY<field8; 3 = segment (actor prev pos @0x2C/30/34) crossing rotated z=0 plane, t = pz/(pz-rz), fabsf(lerp x) < radius, 0 <= lerp y < field8. Frame words match the target from dx down to zz when the zone pointer is not a local (arg1 cast at each use); f32 stack slots 0x44/0x40/0x38/0x34 = fx/tz/fpx/tpz. Remaining: actor in a0 (target a3), 4 extra bottom spill words, case-3 register/temp layout, case 0/2 rotated z is f18 like 2E4C.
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
    s16 ry;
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
            cs = ((GameCDE80Zone *)arg1)->field30;
            sn = ((GameCDE80Zone *)arg1)->field2C;
            dx = fx * cs - fz * sn;
            tz = fz * cs + fx * sn;
            cs = ((GameCDE80Zone *)arg1)->field28;
            sn = ((GameCDE80Zone *)arg1)->field24;
            fx = dy;
            dz = tz * cs - fx * sn;
            dy = fx * cs + tz * sn;
        }
        if (func_150AD960(dx, dz, 0, 0) < ((GameCDE80Zone *)arg1)->radius + extra && dy > 0 && dy < ((GameCDE80Zone *)arg1)->field8) {
            return 0;
        }
        return 1;
    case 1:
        if (func_150AD9A0(dx, dy, dz) < ((GameCDE80Zone *)arg1)->radius + extra) {
            return 0;
        }
        return 1;
    case 2:
        fx = dx;
        fz = dz;
        cs = ((GameCDE80Zone *)arg1)->field30;
        sn = ((GameCDE80Zone *)arg1)->field2C;
        dx = fx * cs - fz * sn;
        if (dx < ((GameCDE80Zone *)arg1)->radius + extra && -((GameCDE80Zone *)arg1)->radius - extra < dx) {
            tz = fz * cs + fx * sn;
            cs = ((GameCDE80Zone *)arg1)->field28;
            sn = ((GameCDE80Zone *)arg1)->field24;
            fx = dy;
            rz = tz * cs - fx * sn;
            if (rz < ((GameCDE80Zone *)arg1)->fieldA + extra && -((GameCDE80Zone *)arg1)->fieldA - extra < rz) {
                ry = fx * cs + tz * sn;
                if (ry < ((GameCDE80Zone *)arg1)->field8 && ry > 0) {
                    return 0;
                }
                return 1;
            }
        }
        return 1;
    case 3:
        px = actor->field2C - zx;
        py = actor->field30 - zy;
        pz = actor->field34 - zz;
        fx = dx;
        fz = dz;
        cs = ((GameCDE80Zone *)arg1)->field30;
        sn = ((GameCDE80Zone *)arg1)->field2C;
        dx = fx * cs - fz * sn;
        fpx = px;
        fpz = pz;
        px = fpx * cs - fpz * sn;
        tz = fz * cs + fx * sn;
        tpz = fpz * cs + fpx * sn;
        fx = dy;
        cs = ((GameCDE80Zone *)arg1)->field28;
        sn = ((GameCDE80Zone *)arg1)->field24;
        rz = tz * cs - fx * sn;
        fpx = py;
        pz = tpz * cs - fpx * sn;
        if (pz >= 0) {
            return 1;
        }
        if (rz < 0) {
            return 1;
        }
        ry = fx * cs + tz * sn;
        t = (f32)pz / (f32)(pz - rz);
        if (!(fabsf((f32)px + t * (f32)(dx - px)) < (f32)((GameCDE80Zone *)arg1)->radius)) {
            return 1;
        }
        py = fpx * cs + tpz * sn;
        t = (f32)py + t * (f32)(ry - py);
        if (0.0f <= t && t < (f32)((GameCDE80Zone *)arg1)->field8) {
            return 0;
        }
        return 1;
    }
    }
    return 1;
}
