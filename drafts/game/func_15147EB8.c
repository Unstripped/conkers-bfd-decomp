// func_15147EB8 (src/game/game_175250.c): stage 3: full=23 text=23 reloc=0 shape=22 (one if(1){} FAKE; without it full=41, D7B draft 52). D8BC: (1) points = arg0->points before the count test gives the target lw v0,0x94 placement. (2) arg0 stays a0 with home spills (target) only at >=24 uopt CFG nodes (s0 first-use cost 0.25*nodes vs three calls); one if(1){} (2 nodes) does it; &&-vs-nested ifs, if(failed && onFail), result vars and the points local all stay at 22 nodes; a 3-trip zero loop for head adds the nodes but IDO keeps it a bne loop (3 iterations are not unrolled, also with an f32[3] field). (3) Remaining: target evaluates !failed once in the if(failed) block (sltiu a1,a2,1 in the beqz delay slot, a uopt PRE/CSE temp: spilled to temploc 0x18 across the third callback, narrowed only at the return); every form tried (s32/s8 result var before the if, failed==FALSE, failed!=FALSE, !failed==FALSE, failed==TRUE) copy-propagates result into its two uses (sltiu in the then-arm and again at the return, failed spilled sb/lb) or branches on a1. Likely 5th named word = a result local. Frame 0x30 target vs 0x20 here.
typedef struct D8BCTrailPoint {
    Vec3f position;
    f32 velocity;
    u16 phase;
    u8 pad12[2];
} D8BCTrailPoint;

typedef struct D8BCTrailMotion {
    u8 pad0[0x18];
    u8 flags;
    u8 pad19[2];
    u8 limit;
    s16 threshold;
    s16 scale;
    u8 checkA;
    u8 checkB;
    u8 onFail;
} D8BCTrailMotion;

typedef struct D8BCTrail {
    u8 pad0[0x1C];
    s16 level;
    u8 pad1E[0x2C - 0x1E];
    s8 count;
    s8 start;
    u8 pad2E[0x54 - 0x2E];
    Vec3f head;
    u8 pad60[0x94 - 0x60];
    D8BCTrailPoint *points;
    D8BCTrailMotion *motion;
} D8BCTrail;

s8 func_15147EB8(D8BCTrail *arg0) {
    D8BCTrailMotion *motion;
    s8 failed;
    s32 limit;
    D8BCTrailPoint *points;

    motion = arg0->motion;
    if (1) {} // FAKE
    failed = FALSE;
    if (motion->checkA != 0) {
        if (D_8008A3E0[motion->checkA](arg0) == 0) {
            failed = TRUE;
        }
    }
    if (motion->checkB != 0 && !failed) {
        if (D_8008A3F8[motion->checkB](arg0) == 0) {
            failed = TRUE;
        }
    }
    if ((motion->flags & 0x40) && !failed) {
        if (arg0->level < motion->threshold) {
            limit = arg0->level * motion->scale;
            if (limit < motion->limit) {
                motion->limit = limit;
            }
        }
    }
    if (failed) {
        if (motion->onFail != 0) {
            D_8008A42C[motion->onFail](arg0, !failed, failed);
        }
    }
    points = arg0->points;
    if (arg0->count > 0) {
        arg0->head = points[arg0->start].position;
    } else {
        arg0->head.x = 0.0f;
        arg0->head.y = 0.0f;
        arg0->head.z = 0.0f;
    }
    return !failed;
}
